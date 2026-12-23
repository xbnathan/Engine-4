#pragma once

#include <memory>
#include <functional>

namespace engine4
{
    // provides in game debug console
    class Console
    {
    public:
        Console();
        ~Console();

        Console(const Console&) = delete;
        Console& operator=(const Console&) = delete;

        void ToggleConsole();

        // returns or changes amount of screen space reserved for console
        int GetReservedHeight() const;
        void SetReservedHeight(int height);

        void SetCommandCallbacks(std::function<float()> getFPS, std::function<void()> quitGame, std::function<void(float)> setVolume);

        void Render();

    private:
        // hides console implementation and its ImGui dependencies
        struct Impl;
        std::unique_ptr<Impl> impl_;
    };
}
