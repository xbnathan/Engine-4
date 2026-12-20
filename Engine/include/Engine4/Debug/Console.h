#pragma once

#include <memory>

namespace engine4
{
    class Console
    {
    public:
        Console();
        ~Console();

        Console(const Console&) = delete;
        Console& operator=(const Console&) = delete;

        void ToggleConsole();

        int GetReservedHeight() const;
        void SetReservedHeight(int height);

        void Render();

    private:
        struct Impl;
        std::unique_ptr<Impl> impl_;
    };
}
