#include <engine4/Input.h>
#include <SDL3/SDL.h>

namespace engine4 {

    SDL_Scancode ToScancode(Key key)
    {
        switch (key)
        {
        case Key::Left:   return SDL_SCANCODE_A;
        case Key::Right:  return SDL_SCANCODE_D;
        case Key::Up:     return SDL_SCANCODE_W;
        case Key::Down:   return SDL_SCANCODE_S;
        case Key::Space:  return SDL_SCANCODE_SPACE;
        case Key::Escape: return SDL_SCANCODE_ESCAPE;
        case Key::L:      return SDL_SCANCODE_L;
        case Key::K:      return SDL_SCANCODE_K;
        }

        return SDL_SCANCODE_UNKNOWN;
    }

    void Input::Update() noexcept
    {
        int keyCount = 0;
        const bool* keyboard = SDL_GetKeyboardState(&keyCount);

        if (!keyboard) return;

        for (int i = 0; i < keyCount && i < SDL_SCANCODE_COUNT; ++i)
        {
            prevKeystate_[i] = currentKeystate_[i];
            currentKeystate_[i] = keyboard[i];
        }
    }

    bool Input::IsKeyDown(Key key) const noexcept
    {
        const auto scancode = ToScancode(key);
        if (scancode < 0 || scancode >= SDL_SCANCODE_COUNT) return false;

        return currentKeystate_[ToScancode(key)];
    }

    bool Input::IsKeyPressed(Key key) const noexcept
    {
        const auto scancode = ToScancode(key);
        if (scancode < 0 || scancode >= SDL_SCANCODE_COUNT) return false;

        return currentKeystate_[scancode] &&
            !prevKeystate_[scancode];
    }

    bool Input::IsKeyReleased(Key key) const noexcept
    {
        const auto scancode = ToScancode(key);
        if (scancode < 0 || scancode >= SDL_SCANCODE_COUNT) return false;

        return !currentKeystate_[scancode] &&
            prevKeystate_[scancode];
    }
}