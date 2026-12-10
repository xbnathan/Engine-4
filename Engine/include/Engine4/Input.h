#pragma once
#include <Engine4/Engine.h>
#include <array>
#include <SDL3/SDL_scancode.h>

namespace engine4 {

	enum class Key
	{
		Left,
		Right,
		Up,
		Down,
		Space,
		Escape,
		K,
		L
	};

	class ENGINE_API Input final {
	public:
		void Update() noexcept;

		bool IsKeyDown(Key key) const noexcept;

		bool IsKeyPressed(Key key) const noexcept;
		bool IsKeyReleased(Key key) const noexcept;

	private:
		std::array<bool, SDL_SCANCODE_COUNT> prevKeystate_{};
		std::array<bool, SDL_SCANCODE_COUNT> currentKeystate_{};
	};
}
