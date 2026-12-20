#include <Engine4/Debug/Console.h>

#include <Log.h>
#include <imterm/terminal.hpp>
#include <imterm/terminal_helpers.hpp>

#include <mutex>
#include <algorithm>
#include <stdexcept>

namespace engine4
{
    class ConsoleTerminalHelper : public ImTerm::basic_spdlog_terminal_helper<ConsoleTerminalHelper, void, std::mutex>
    {
    public:
        ConsoleTerminalHelper()
        {
            add_command_({ "clear ", "Clears the console", Clear, NoCompletion });
            add_command_({ "echo ", "Prints text to the console", Echo, NoCompletion });
        }

        static std::vector<std::string> NoCompletion(argument_type&) { return {}; }

        static void Clear(argument_type& arg)
        {
            arg.term.clear();
        }

        static void Echo(argument_type& arg)
        {
            if (arg.command_line.empty()) { return; }
            std::string message;
            for (auto it = std::next(arg.command_line.begin()); it != arg.command_line.end(); ++it) { if (it != std::next(arg.command_line.begin())) { message += " "; } message += *it; }
            arg.term.add_text(std::move(message));
        }
    };

    struct Console::Impl
    {
        std::shared_ptr<ConsoleTerminalHelper> sink;
        ImTerm::terminal<ConsoleTerminalHelper> terminal;
        bool visible = true;
        bool resizing = false;
        bool terminalOpen = true;

        int reservedHeight = 250;
        int minimumHeight = 100;
        int maximumHeight = 600;

        Impl() : sink(std::make_shared<ConsoleTerminalHelper>()), terminal("Engine4 Console", 900, 400, sink)
        {
            auto engineLogger = Log::GetEngineLogger();
            auto gameLogger = Log::GetGameLogger();

            terminal.allow_x_resize();
            terminal.allow_y_resize();

            if (!engineLogger || !gameLogger) { throw std::runtime_error("Log::Init() must be called before creating the Console."); }

            engineLogger->sinks().push_back(sink);
            gameLogger->sinks().push_back(sink);
        }

        ~Impl()
        {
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
        impl_->visible = !impl_->visible;
        impl_->resizing = false;
        ImGui::SetMouseCursor(ImGuiMouseCursor_Arrow);
    }

    int Console::GetReservedHeight() const
    {
        return impl_->visible ? impl_->reservedHeight : 0;
    }

    void Console::SetReservedHeight(int height)
    {
        impl_->reservedHeight = height;
    }

    void Console::Render()
    {
        if (!impl_->visible) { impl_->resizing = false; return; }

        ImGuiViewport* viewport = ImGui::GetMainViewport();

        const float dividerHeight = 14.0f;
        const float minimumGameHeight = 100.0f;
        const float availableHeight = viewport->WorkSize.y;

        const int maximumHeight = std::max(impl_->minimumHeight, static_cast<int>(availableHeight - minimumGameHeight));

        impl_->reservedHeight = std::clamp(impl_->reservedHeight, impl_->minimumHeight, std::min(impl_->maximumHeight, maximumHeight));

        const ImVec2 consolePosition(viewport->WorkPos.x, viewport->WorkPos.y + availableHeight - static_cast<float>(impl_->reservedHeight));
        const ImVec2 consoleSize(viewport->WorkSize.x, static_cast<float>(impl_->reservedHeight));

        ImGui::SetNextWindowPos(consolePosition, ImGuiCond_Always);
        ImGui::SetNextWindowSize(consoleSize, ImGuiCond_Always);

        impl_->terminalOpen = impl_->terminal.show();

        if (!impl_->terminalOpen) { impl_->visible = false; impl_->resizing = false; return; }

        const ImVec2 dividerPosition(viewport->WorkPos.x, consolePosition.y - dividerHeight);

        ImGui::SetNextWindowPos(dividerPosition, ImGuiCond_Always);
        ImGui::SetNextWindowSize(ImVec2(viewport->WorkSize.x, dividerHeight), ImGuiCond_Always);

        ImGui::Begin("##ConsoleResizeDivider", nullptr, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoBackground | ImGuiWindowFlags_NoSavedSettings | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoScrollbar | ImGuiWindowFlags_NoScrollWithMouse | ImGuiWindowFlags_NoFocusOnAppearing);

        ImGui::InvisibleButton("##ConsoleResizeButton", ImVec2(viewport->WorkSize.x, dividerHeight));

        if (ImGui::IsItemHovered(ImGuiHoveredFlags_AllowWhenBlockedByActiveItem) || ImGui::IsItemActive()) { ImGui::SetMouseCursor(ImGuiMouseCursor_ResizeNS); }

        impl_->resizing = ImGui::IsItemActive();

        if (impl_->resizing) {
            impl_->reservedHeight -= static_cast<int>(ImGui::GetIO().MouseDelta.y);
            impl_->reservedHeight = std::clamp(impl_->reservedHeight, impl_->minimumHeight, std::min(impl_->maximumHeight, maximumHeight));
        }

        ImGui::End();
    }
}
