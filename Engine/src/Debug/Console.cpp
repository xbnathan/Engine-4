#include <Engine4/Debug/Console.h>

#include <Log.h>
#include <imterm/terminal_helpers.hpp>

namespace engine4
{
    // provides additional commands for in-game terminal
    class ConsoleTerminalHelper : public ImTerm::basic_spdlog_terminal_helper<ConsoleTerminalHelper, void, std::mutex>
    {
    public:
        inline static std::function<float()> getFPSCallback;
        inline static std::function<void()> quitCallback;
        inline static std::function<void(float)> volumeCallback;

        ConsoleTerminalHelper()
        {
            // register commands available in console
            add_command_({ "help ", "Displays available commands", Help, NoCompletion });
            add_command_({ "clear ", "Clears the console", Clear, NoCompletion });
            add_command_({ "echo ", "Prints text to the console", Echo, NoCompletion });
            add_command_({ "fps ", "Displays current frame rate", FPS, NoCompletion });
            add_command_({ "quit ", "Closes the game", Quit, NoCompletion });
            add_command_({ "set_volume ", "Changes game volume", SetVolume, NoCompletion });
        }

        // disables command suggestions
        static std::vector<std::string> NoCompletion(argument_type&) { return {}; }

        static void Help(argument_type& arg)
        {
            // display available console commands
            arg.term.add_text("Available commands:");
            arg.term.add_text("help - Displays available commands");
            arg.term.add_text("clear - Clears the console");
            arg.term.add_text("echo - Prints text to the console");
            arg.term.add_text("fps - Displays current frame rate");
            arg.term.add_text("quit - Closes the game");
            arg.term.add_text("set_volume - Changes master volume (0.0 - 1.0)");
        }

        static void Clear(argument_type& arg)
        {
            // clear all text from terminal
            arg.term.clear();
        }

        static void Echo(argument_type& arg)
        {
            if (arg.command_line.empty()) { return; }

            // combine command arguments into single message
            std::string message;
            for (auto it = std::next(arg.command_line.begin()); it != arg.command_line.end(); ++it) { if (it != std::next(arg.command_line.begin())) { message += " "; } message += *it; }

            // display message in terminal
            arg.term.add_text(std::move(message));
        }

        static void FPS(argument_type& arg)
        {
            // display current engine frame rate
            if (getFPSCallback) { arg.term.add_text("FPS: " + std::to_string(static_cast<int>(getFPSCallback()))); }
        }

        static void Quit(argument_type& arg)
        {
            // request engine shutdown
            if (quitCallback) { quitCallback(); arg.term.add_text("Shutting down engine..."); }
        }

        static void SetVolume(argument_type& arg)
        {
            if (arg.command_line.size() < 2) { arg.term.add_text("Usage: set_volume <0.0 - 1.0>"); return; }

            try {
                // parse requested master volume
                float volume = std::stof(arg.command_line[1]);

                // validate volume range
                if (volume < 0.0f || volume > 1.0f) { arg.term.add_text("Volume must be between 0.0 and 1.0."); return; }

                // apply requested master volume
                if (volumeCallback) { volumeCallback(volume); arg.term.add_text("Master volume set to " + std::to_string(static_cast<int>(volume * 100.0f)) + "%"); }
            }
            catch (...) { arg.term.add_text("Invalid volume value."); }
        }
    };

    struct Console::Impl
    {
        // terminal shared with engine and game loggers
        std::shared_ptr<ConsoleTerminalHelper> sink;

        ImTerm::terminal<ConsoleTerminalHelper> terminal;

        bool visible = true;
        bool resizing = false;
        bool terminalOpen = true;

        // default and allowed console heights
        int reservedHeight = 250;
        int minimumHeight = 100;
        int maximumHeight = 600;

        Impl() : sink(std::make_shared<ConsoleTerminalHelper>()), terminal("Engine4 Console", 900, 400, sink)
        {
            // retrieve engine and game loggers
            auto engineLogger = Log::GetEngineLogger();
            auto gameLogger = Log::GetGameLogger();

            // allow terminal window to be resized
            terminal.allow_x_resize();
            terminal.allow_y_resize();

            // position autocomplete suggestions above the command input
            terminal.set_autocomplete_pos(ImTerm::position::up);

            if (!engineLogger || !gameLogger) { throw std::runtime_error("Log::Init() must be called before creating the Console."); }

            // connect both loggers to console output
            engineLogger->sinks().push_back(sink);
            gameLogger->sinks().push_back(sink);
        }

        ~Impl()
        {
            // remove console sink from both loggers before destroying it
            auto removeSink = [this](const std::shared_ptr<spdlog::logger>& logger)
            {
                    if (!logger) { return; }

                    auto& sinks = logger->sinks();

                    sinks.erase(std::remove_if(sinks.begin(), sinks.end(), [this](const auto& existing) { return existing.get() == sink.get(); }), sinks.end());
            };

            removeSink(Log::GetEngineLogger());
            removeSink(Log::GetGameLogger());
        }
    };

    Console::Console() : impl_(std::make_unique<Impl>()) {}

    Console::~Console() = default;

    void Console::ToggleConsole()
    {
        // toggle visibility and reset resizing state
        impl_->visible = !impl_->visible;
        impl_->resizing = false;

        ImGui::SetMouseCursor(ImGuiMouseCursor_Arrow);
    }

    int Console::GetReservedHeight() const
    {
        // reserve no screen space when console is hidden
        return impl_->visible ? impl_->reservedHeight : 0;
    }

    void Console::SetReservedHeight(int height) { impl_->reservedHeight = height; }

    void Console::SetCommandCallbacks(std::function<float()> getFPS, std::function<void()> quitGame, std::function<void(float)> setVolume)
    {
        // connect console commands to engine functionality
        ConsoleTerminalHelper::getFPSCallback = std::move(getFPS);
        ConsoleTerminalHelper::quitCallback = std::move(quitGame);
        ConsoleTerminalHelper::volumeCallback = std::move(setVolume);
    }

    void Console::Render()
    {
        // skip rendering when console is hidden
        if (!impl_->visible) { impl_->resizing = false; return; }

        ImGuiViewport* viewport = ImGui::GetMainViewport();

        const float dividerHeight = 14.0f;
        const float minimumGameHeight = 100.0f;
        const float availableHeight = viewport->WorkSize.y;

        // calculate maximum console height while keeping space for game
        const int maximumHeight = std::max(impl_->minimumHeight, static_cast<int>(availableHeight - minimumGameHeight));

        // keep console height within allowed limits
        impl_->reservedHeight = std::clamp(impl_->reservedHeight, impl_->minimumHeight, std::min(impl_->maximumHeight, maximumHeight));

        // position console at bottom of available screen area
        const ImVec2 consolePosition(viewport->WorkPos.x, viewport->WorkPos.y + availableHeight - static_cast<float>(impl_->reservedHeight));
        const ImVec2 consoleSize(viewport->WorkSize.x, static_cast<float>(impl_->reservedHeight));

        ImGui::SetNextWindowPos(consolePosition, ImGuiCond_Always);
        ImGui::SetNextWindowSize(consoleSize, ImGuiCond_Always);

        // render terminal and check if it was closed
        impl_->terminalOpen = impl_->terminal.show();

        if (!impl_->terminalOpen) { impl_->visible = false; impl_->resizing = false; return; }

        // create divider above console for resizing
        const ImVec2 dividerPosition(viewport->WorkPos.x, consolePosition.y - dividerHeight);

        ImGui::SetNextWindowPos(dividerPosition, ImGuiCond_Always);
        ImGui::SetNextWindowSize(ImVec2(viewport->WorkSize.x, dividerHeight), ImGuiCond_Always);

        ImGui::Begin("##ConsoleResizeDivider", nullptr, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoBackground | ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse | ImGuiWindowFlags_NoFocusOnAppearing);

        // create invisible button to detect interaction with divider
        ImGui::InvisibleButton("##ConsoleResizeButton", ImVec2(viewport->WorkSize.x, dividerHeight));

        // change cursor when divider can be resized
        if (ImGui::IsItemHovered(ImGuiHoveredFlags_AllowWhenBlockedByActiveItem) || ImGui::IsItemActive()) { ImGui::SetMouseCursor(ImGuiMouseCursor_ResizeNS); }

        // track whether divider is currently being dragged
        impl_->resizing = ImGui::IsItemActive();

        if (impl_->resizing) {
            // adjust console height using mouse movement
            impl_->reservedHeight -= static_cast<int>(ImGui::GetIO().MouseDelta.y);

            // keep resized height within allowed limits
            impl_->reservedHeight = std::clamp(impl_->reservedHeight, impl_->minimumHeight, std::min(impl_->maximumHeight, maximumHeight));
        }

        ImGui::End();
    }
}
