#pragma once
#include <Engine4/Engine.h>
#include <array>
#include <SDL3/SDL_scancode.h>

namespace engine4 {

    enum class Key
    {
        // letters
        A, B, C, D, E, F, G, H, I, J, K, L, M,
        N, O, P, Q, R, S, T, U, V, W, X, Y, Z,

        // numbers
        Num1, Num2, Num3, Num4, Num5,
        Num6, Num7, Num8, Num9, Num0,

        // function keys
        F1, F2, F3, F4, F5, F6, F7, F8, F9, F10, F11, F12,
        F13, F14, F15, F16, F17, F18, F19, F20, F21, F22, F23, F24,

        // arrow keys
        Left, Right, Up, Down,

        // control keys
        Return, Escape, Backspace, Tab, Space,
        CapsLock, Delete, Insert, Home, End,
        PageUp, PageDown, PrintScreen, ScrollLock, Pause,

        // modifier keys
        LeftControl, RightControl,
        LeftShift, RightShift,
        LeftAlt, RightAlt,
        LeftGUI, RightGUI,

        // punctuation and symbols
        Minus, Equals, LeftBracket, RightBracket,
        Backslash, NonUSHash, Semicolon, Apostrophe,
        Grave, Comma, Period, Slash, NonUSBackslash,

        // numeric keypad
        NumLock, KeypadDivide, KeypadMultiply,
        KeypadMinus, KeypadPlus, KeypadEnter,
        Keypad1, Keypad2, Keypad3, Keypad4, Keypad5,
        Keypad6, Keypad7, Keypad8, Keypad9, Keypad0,
        KeypadPeriod, KeypadEquals, KeypadComma,

        // additional keys
        Application, Menu, Power, Execute, Help,
        Select, Stop, Again, Undo, Cut, Copy, Paste,
        Find, Mute, VolumeUp, VolumeDown,

        // any other key
        Unknown
    };

    enum class MouseButton
    {
        Left = 1,
        Middle = 2,
        Right = 3,
        X1 = 4,
        X2 = 5,
        Unknown = 0
    };

	class ENGINE_API Input final {
	public:
		void Update() noexcept;

        // handle key presses
		bool IsKeyDown(Key key) const noexcept;
		bool IsKeyPressed(Key key) const noexcept;
		bool IsKeyReleased(Key key) const noexcept;

        // handle mouse button presses
        bool IsMouseButtonDown(MouseButton button) const noexcept;
        bool IsMouseButtonPressed(MouseButton button) const noexcept;
        bool IsMouseButtonReleased(MouseButton button) const noexcept;

        bool IsKeyboardCaptured() const;
        bool IsMouseCaptured() const;

        void EndFixedUpdate() noexcept;

    private:

        // all possible key states
        std::array<bool, SDL_SCANCODE_COUNT> prevKeystate_{};
        std::array<bool, SDL_SCANCODE_COUNT> currentKeystate_{};
        std::array<bool, SDL_SCANCODE_COUNT> pressedKeystate_{};
        std::array<bool, SDL_SCANCODE_COUNT> releasedKeystate_{};

        // all possible mouse button states
        std::array<bool, 6> prevMouseState_{};
        std::array<bool, 6> currentMouseState_{};
        std::array<bool, 6> pressedMouseState_{};
        std::array<bool, 6> releasedMouseState_{};
	};
}
