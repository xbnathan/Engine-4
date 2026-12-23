#include <Engine4/Input.h>
#include <SDL3/SDL.h>
#include <SDL3/SDL_mouse.h>
#include <imgui.h>

namespace engine4 {

    SDL_Scancode ToScancode(Key key)
    {
        static constexpr std::array<SDL_Scancode, static_cast<size_t>(Key::Unknown) + 1> scancodes =
        {
            // Letters
            SDL_SCANCODE_A, SDL_SCANCODE_B, SDL_SCANCODE_C, SDL_SCANCODE_D,
            SDL_SCANCODE_E, SDL_SCANCODE_F, SDL_SCANCODE_G, SDL_SCANCODE_H,
            SDL_SCANCODE_I, SDL_SCANCODE_J, SDL_SCANCODE_K, SDL_SCANCODE_L,
            SDL_SCANCODE_M, SDL_SCANCODE_N, SDL_SCANCODE_O, SDL_SCANCODE_P,
            SDL_SCANCODE_Q, SDL_SCANCODE_R, SDL_SCANCODE_S, SDL_SCANCODE_T,
            SDL_SCANCODE_U, SDL_SCANCODE_V, SDL_SCANCODE_W, SDL_SCANCODE_X,
            SDL_SCANCODE_Y, SDL_SCANCODE_Z,

            // Numbers
            SDL_SCANCODE_1, SDL_SCANCODE_2, SDL_SCANCODE_3, SDL_SCANCODE_4,
            SDL_SCANCODE_5, SDL_SCANCODE_6, SDL_SCANCODE_7, SDL_SCANCODE_8,
            SDL_SCANCODE_9, SDL_SCANCODE_0,

            // Function keys
            SDL_SCANCODE_F1, SDL_SCANCODE_F2, SDL_SCANCODE_F3, SDL_SCANCODE_F4,
            SDL_SCANCODE_F5, SDL_SCANCODE_F6, SDL_SCANCODE_F7, SDL_SCANCODE_F8,
            SDL_SCANCODE_F9, SDL_SCANCODE_F10, SDL_SCANCODE_F11, SDL_SCANCODE_F12,
            SDL_SCANCODE_F13, SDL_SCANCODE_F14, SDL_SCANCODE_F15, SDL_SCANCODE_F16,
            SDL_SCANCODE_F17, SDL_SCANCODE_F18, SDL_SCANCODE_F19, SDL_SCANCODE_F20,
            SDL_SCANCODE_F21, SDL_SCANCODE_F22, SDL_SCANCODE_F23, SDL_SCANCODE_F24,

            // Arrow keys
            SDL_SCANCODE_LEFT, SDL_SCANCODE_RIGHT, SDL_SCANCODE_UP, SDL_SCANCODE_DOWN,

            // Control keys
            SDL_SCANCODE_RETURN, SDL_SCANCODE_ESCAPE, SDL_SCANCODE_BACKSPACE,
            SDL_SCANCODE_TAB, SDL_SCANCODE_SPACE, SDL_SCANCODE_CAPSLOCK,
            SDL_SCANCODE_DELETE, SDL_SCANCODE_INSERT, SDL_SCANCODE_HOME,
            SDL_SCANCODE_END, SDL_SCANCODE_PAGEUP, SDL_SCANCODE_PAGEDOWN,
            SDL_SCANCODE_PRINTSCREEN, SDL_SCANCODE_SCROLLLOCK, SDL_SCANCODE_PAUSE,

            // Modifier keys
            SDL_SCANCODE_LCTRL, SDL_SCANCODE_RCTRL,
            SDL_SCANCODE_LSHIFT, SDL_SCANCODE_RSHIFT,
            SDL_SCANCODE_LALT, SDL_SCANCODE_RALT,
            SDL_SCANCODE_LGUI, SDL_SCANCODE_RGUI,

            // Punctuation and symbols
            SDL_SCANCODE_MINUS, SDL_SCANCODE_EQUALS,
            SDL_SCANCODE_LEFTBRACKET, SDL_SCANCODE_RIGHTBRACKET,
            SDL_SCANCODE_BACKSLASH, SDL_SCANCODE_NONUSHASH,
            SDL_SCANCODE_SEMICOLON, SDL_SCANCODE_APOSTROPHE,
            SDL_SCANCODE_GRAVE, SDL_SCANCODE_COMMA,
            SDL_SCANCODE_PERIOD, SDL_SCANCODE_SLASH,
            SDL_SCANCODE_NONUSBACKSLASH,

            // Numeric keypad
            SDL_SCANCODE_NUMLOCKCLEAR, SDL_SCANCODE_KP_DIVIDE,
            SDL_SCANCODE_KP_MULTIPLY, SDL_SCANCODE_KP_MINUS,
            SDL_SCANCODE_KP_PLUS, SDL_SCANCODE_KP_ENTER,
            SDL_SCANCODE_KP_1, SDL_SCANCODE_KP_2, SDL_SCANCODE_KP_3,
            SDL_SCANCODE_KP_4, SDL_SCANCODE_KP_5, SDL_SCANCODE_KP_6,
            SDL_SCANCODE_KP_7, SDL_SCANCODE_KP_8, SDL_SCANCODE_KP_9,
            SDL_SCANCODE_KP_0, SDL_SCANCODE_KP_PERIOD,
            SDL_SCANCODE_KP_EQUALS, SDL_SCANCODE_KP_COMMA,

            // Additional keys
            SDL_SCANCODE_APPLICATION, SDL_SCANCODE_MENU, SDL_SCANCODE_POWER,
            SDL_SCANCODE_EXECUTE, SDL_SCANCODE_HELP, SDL_SCANCODE_SELECT,
            SDL_SCANCODE_STOP, SDL_SCANCODE_AGAIN, SDL_SCANCODE_UNDO,
            SDL_SCANCODE_CUT, SDL_SCANCODE_COPY, SDL_SCANCODE_PASTE,
            SDL_SCANCODE_FIND, SDL_SCANCODE_MUTE, SDL_SCANCODE_VOLUMEUP,
            SDL_SCANCODE_VOLUMEDOWN,

            // Miscellaneous
            SDL_SCANCODE_UNKNOWN
        };

        const auto index = static_cast<size_t>(key);
        return index < scancodes.size() ? scancodes[index] : SDL_SCANCODE_UNKNOWN;
    }

    void Input::Update() noexcept
    {
        int keyCount = 0;

        // retrieve current key states
        const bool* keyboard = SDL_GetKeyboardState(&keyCount);

        if (keyboard)
        {
            for (int i = 0; i < SDL_SCANCODE_COUNT; ++i)
            {
                prevKeystate_[i] = currentKeystate_[i];
                currentKeystate_[i] = i < keyCount ? keyboard[i] : false;
                pressedKeystate_[i] = pressedKeystate_[i] || (currentKeystate_[i] && !prevKeystate_[i]);
                releasedKeystate_[i] = releasedKeystate_[i] || (!currentKeystate_[i] && prevKeystate_[i]);
            }
        }

        // retrieve current mouse button states
        const SDL_MouseButtonFlags mouse = SDL_GetMouseState(nullptr, nullptr);

        for (int i = SDL_BUTTON_LEFT; i <= SDL_BUTTON_X2; ++i)
        {
            prevMouseState_[i] = currentMouseState_[i];
            currentMouseState_[i] = (mouse & SDL_BUTTON_MASK(i)) != 0;
            pressedMouseState_[i] = pressedMouseState_[i] || (currentMouseState_[i] && !prevMouseState_[i]);
            releasedMouseState_[i] = releasedMouseState_[i] || (!currentMouseState_[i] && prevMouseState_[i]);
        }
    }

    // key state checks
    bool Input::IsKeyDown(Key key) const noexcept
    {
        const auto scancode = ToScancode(key);
        if (scancode == SDL_SCANCODE_UNKNOWN) return false;

        return currentKeystate_[scancode];
    }

    bool Input::IsKeyPressed(Key key) const noexcept
    {
        const auto scancode = ToScancode(key);
        if (scancode < 0 || scancode >= SDL_SCANCODE_COUNT) return false;

        return pressedKeystate_[scancode];
    }

    bool Input::IsKeyReleased(Key key) const noexcept
    {
        const auto scancode = ToScancode(key);
        if (scancode < 0 || scancode >= SDL_SCANCODE_COUNT) return false;

        return releasedKeystate_[scancode];
    }

    // mouse state checks
    bool Input::IsMouseButtonDown(MouseButton button) const noexcept
    {
        const auto index = static_cast<size_t>(button);
        if (index == 0 || index >= currentMouseState_.size()) return false;

        return currentMouseState_[index];
    }

    bool Input::IsMouseButtonPressed(MouseButton button) const noexcept
    {
        const auto index = static_cast<size_t>(button);
        if (index == 0 || index >= pressedMouseState_.size()) return false;

        return pressedMouseState_[index];
    }

    bool Input::IsMouseButtonReleased(MouseButton button) const noexcept
    {
        const auto index = static_cast<size_t>(button);
        if (index == 0 || index >= releasedMouseState_.size()) return false;

        return releasedMouseState_[index];
    }

    bool Input::IsKeyboardCaptured() const { return ImGui::GetIO().WantCaptureKeyboard; }

    bool Input::IsMouseCaptured() const { return ImGui::GetIO().WantCaptureMouse; }

    void Input::EndFixedUpdate() noexcept
    {
        pressedKeystate_.fill(false);
        releasedKeystate_.fill(false);
        pressedMouseState_.fill(false);
        releasedMouseState_.fill(false);
    }
}
