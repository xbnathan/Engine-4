#include <Engine4/Engine.h>
#include <Engine4/Rendering/Renderer.h>
#include <Engine4/Input.h>
#include <Engine4/FileSystems/VFS.h>
#include <Engine4/Rendering/ResourceManager.h>
#include <Engine4/Audio/AudioSystem.h>
#include <Engine4/Debug/Console.h>

#include <imgui_impl_sdl3.h>

namespace engine4 
{
    namespace 
    {
        // fixed update interval used by engine
        constexpr double fixedStepTime = 1.0 / 60.0;
    }

    // Define implementation details of Engine.
    // You can see that we are specifically using SDL here without exposing it in the header file.
    struct Engine::Impl 
    {
        // automatically destroys SDL window when pointer is released
        struct WindowDeleter 
        {
            void operator()(SDL_Window* window) const noexcept
            {
                if (window) SDL_DestroyWindow(window);
            }
        };

        std::unique_ptr<SDL_Window, WindowDeleter> window;

        bool running = false;
        bool sdlInitialised = false;
        bool quit = false;

        float currentFPS = 0.0f;
        bool vsyncEnabled = false;

        VFS fileSystem;
        std::filesystem::path basePath;
        std::unique_ptr<Renderer> renderer;
        std::unique_ptr<ResourceManager> resources;
        std::unique_ptr<Input> inputSystem;
        std::unique_ptr<AudioSystem> audioSystem;
        std::unique_ptr<engine4::Console> console;

        ~Impl() { Shutdown(); }

        void Shutdown() noexcept 
        {
            // release engine systems before shutting down SDL
            console.reset();
            audioSystem.reset();
            resources.reset();
            renderer.reset();
            window.reset();

            if (sdlInitialised)
                SDL_Quit();

            sdlInitialised = false;
        }

        void PollEvents() 
        {
            SDL_Event event;

            // process all pending SDL events
            while (SDL_PollEvent(&event)) {
                ImGui_ImplSDL3_ProcessEvent(&event);

                // request engine shutdown when window is closed
                if (event.type == SDL_EVENT_QUIT || event.type == SDL_EVENT_WINDOW_CLOSE_REQUESTED)
                    quit = true;

                // toggle debug console with F1
                if (event.type == SDL_EVENT_KEY_DOWN && event.key.key == SDLK_F1 && console) { console->ToggleConsole(); }

                // flag window changes for handling by engine
                if (event.type == SDL_EVENT_WINDOW_RESIZED || event.type == SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED) { running = true; }

                // toggle fullscreen with F11, ignoring repeated key presses
                if (event.type == SDL_EVENT_KEY_DOWN && event.key.key == SDLK_F11 && !event.key.repeat) { SDL_SetWindowFullscreen(window.get(), !(SDL_GetWindowFlags(window.get()) & SDL_WINDOW_FULLSCREEN)); }
            }
        }
    };

    Engine::Engine() : impl_(std::make_unique<Impl>()) {}
    Engine::~Engine() = default;

    Renderer& Engine::Graphics() noexcept { return *impl_->renderer; }

    Input& Engine::InputSystem() noexcept { return *impl_->inputSystem; }

    VFS& Engine::FileSystem() noexcept { return impl_->fileSystem; }

    ResourceManager& Engine::Resources() noexcept { return *impl_->resources; }

    const std::filesystem::path& Engine::BasePath() const noexcept { return impl_->basePath; }

    AudioSystem& Engine::Audio() noexcept { return *impl_->audioSystem; }

    Console& Engine::Console() noexcept { return *impl_->console; }

    void Engine::SetWindowSize(int width, int height)
    {
        // only resize window when dimensions are valid
        if (impl_->window && width > 0 && height > 0) { SDL_SetWindowSize(impl_->window.get(), width, height); }
    }

    void Engine::SetFullscreen(bool fullscreen) { if (impl_->window) { SDL_SetWindowFullscreen(impl_->window.get(), fullscreen); } }

    void Engine::SetConsoleReservedHeight(int height) { impl_->renderer->SetReservedBottomHeight(height); }

    void Engine::ToggleFullscreen() { SetFullscreen(!IsFullscreen()); }

    bool Engine::IsFullscreen() const noexcept { return impl_->window && (SDL_GetWindowFlags(impl_->window.get()) & SDL_WINDOW_FULLSCREEN); }

    //This is mostly SDL boilerplate. Don't worry about it too much.
    bool Engine::Initialise(const char* title, int width, int height) 
    {
        // reject invalid settings or repeated initialisation
        if (impl_->sdlInitialised || !title || width <= 0 || height <= 0)
            return false;

        // initialise SDL video and report any errors
        if (!SDL_Init(SDL_INIT_VIDEO)) {
            std::fprintf(stderr, "SDL_Init: %s\n", SDL_GetError());
            return false;
        }

        impl_->sdlInitialised = true;

        // create application window
        impl_->window.reset(SDL_CreateWindow(title, width, height, SDL_WINDOW_RESIZABLE));

        if (!impl_->window) {
            std::fprintf(stderr, "SDL_CreateWindow: %s\n", SDL_GetError());
            impl_->Shutdown();
            return false;
        }

        // create renderer and clean up if initialisation fails
        try {
            impl_->renderer =
                std::make_unique<engine4::Renderer>(impl_->window.get());
        }

        catch (const std::exception& error) {
            std::fprintf(stderr, "Renderer initialisation failed: %s\n",
                error.what());
            impl_->Shutdown();
            return false;
        }

        // create remaining engine systems
        impl_->inputSystem = std::make_unique<Input>();

        impl_->resources = std::make_unique<ResourceManager>(impl_->fileSystem, *impl_->renderer);

        impl_->audioSystem = std::make_unique<AudioSystem>();

        // audio failure does not prevent rest of engine from initialising
        if (!impl_->audioSystem->Initialise())
            std::fprintf(stderr, "Audio initialisation failed: %s\n", SDL_GetError());

        impl_->console = std::make_unique<engine4::Console>();

        // connect console commands to engine functionality
        impl_->console->SetCommandCallbacks([this]() { return impl_->currentFPS; }, [this]() { Quit(); }, [this](float volume) { Audio().SetMasterVolume(volume); });

        return true;
    }

    // This is the main loop of the engine. It handles events, updates, and rendering.
    // Note that it calls the Application's Start, FixedUpdate, Render, and Stop methods. 
    // This is where the engine and the application interact.
    int Engine::Run(Application& application) 
    {
        // ensure engine has been initialised
        if (!impl_->renderer) return 1;

        impl_->quit = false;

        using Clock = std::chrono::steady_clock;
        auto previousTime = Clock::now();
        double accumulator = 0.0;
        int result = 0;

        try 
        {
            // initialise application before entering main loop
            if (!application.Start(*this)) {
                std::fputs("Application start failed\n", stderr);
                result = 1;
            }

            while (result == 0 && !impl_->quit) {
                // process window and input events
                impl_->PollEvents();

                if (impl_->quit) break;

                // update engine systems that need regular updates
                if (impl_->audioSystem)
                    impl_->audioSystem->Update();

                if (impl_->inputSystem)
                    impl_->inputSystem->Update();

                // calculate time elapsed since previous frame
                const auto now = Clock::now();
                const double elapsed = std::chrono::duration<double>(now - previousTime).count();

                // calculate current frame rate
                if (elapsed > 0.0) { impl_->currentFPS = static_cast<float>(1.0 / elapsed); }

                previousTime = now;

                // accumulate elapsed time for fixed updates
                accumulator += elapsed;

                // run fixed updates as many times as needed to catch up
                while (accumulator >= fixedStepTime && !impl_->quit) {
                    application.FixedUpdate(*this, static_cast<float>(fixedStepTime));
                    impl_->inputSystem->EndFixedUpdate();
                    accumulator -= fixedStepTime;
                }

                if (impl_->quit) break;

                // begin rendering current frame
                impl_->renderer->BeginPass();

                application.Render(*this);

                impl_->renderer->PresentFrame();

                //If we're not using vsync, we need to manually delay to avoid a busy loop that maxes CPU usage.
                if (!impl_->vsyncEnabled)
                    SDL_Delay(1);
            }
        }
        catch (const std::exception& error) {
            std::fprintf(stderr, "Engine run failed: %s\n", error.what());
            result = 1;
        }

        // Stop also runs after a failed Start so partial application setup can unwind.
        try {
            application.Stop(*this);
        }
        catch (const std::exception& error) {
            std::fprintf(stderr, "Application stop failed: %s\n", error.what());
            result = 1;
        }

        return result;
    }

    void Engine::Quit() noexcept { impl_->quit = true; }
}