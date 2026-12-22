#pragma once

#include <filesystem>

#if defined(_WIN32) && defined(ENGINE_BUILD_DLL)
#  define ENGINE_API __declspec(dllexport)
#elif defined(_WIN32)
#  define ENGINE_API __declspec(dllimport)
#else
#  define ENGINE_API
#endif

namespace engine4 
{
    class Renderer;
    class ENGINE_API Engine;
    class Input;
    class VFS;
    class ResourceManager;
    class AudioSystem;
    class Console;

    // Application is what the end developer builds to use your engine.
    // Its lifetime is managed by the engine. The end developer respondes to the calls to Start, Render, etc
    class Application {
    public:
        virtual ~Application() = default;
        virtual bool Start(Engine& engine) = 0;
        virtual void FixedUpdate(Engine& engine, float dt) = 0;
        virtual void Render(Engine& engine) = 0;
        virtual void Stop(Engine& engine) = 0;
    };

    // Owns SDL's video lifetime, window, and renderer. PImpl keeps SDL types private.
    class ENGINE_API Engine final 
    {
    public:
        Engine();
        ~Engine();

		//We do not want to allow copying or moving of the engine, as it manages resources that should not be duplicated or transferred.
        Engine(const Engine&) = delete;     
        Engine& operator=(const Engine&) = delete;
        Engine(Engine&&) = delete;
        Engine& operator=(Engine&&) = delete;

        [[nodiscard]] Renderer& Graphics() noexcept;
        [[nodiscard]] Input& InputSystem() noexcept;
        [[nodiscard]] VFS& FileSystem() noexcept;
        [[nodiscard]] ResourceManager& Resources() noexcept;
        [[nodiscard]] const std::filesystem::path& BasePath() const noexcept;
        [[nodiscard]] engine4::AudioSystem& Audio() noexcept;
        [[nodiscard]] engine4::Console& Console() noexcept;

        void SetWindowSize(int width, int height);
        void SetFullscreen(bool fullscreen);
        void SetConsoleReservedHeight(int height);
        void ToggleFullscreen();
        bool IsFullscreen() const noexcept;

        bool    Initialise(const char* title, int width = 1280, int height = 720);
        int     Run(Application& application);
        void    Quit() noexcept;

    private:
		// The specifics of our engine implementation are hidden in Impl. 
        // This is useful for managing dependencies, which we don't want to expose in our header files.
        // https://en.cppreference.com/cpp/language/pimpl
        struct Impl;
        std::unique_ptr<Impl> impl_;
    };

}
