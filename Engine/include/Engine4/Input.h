#pragma once
#include <engine4/Engine.h>
#include <array>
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
		std::array<bool, 512> prevKeystate_{ };
		std::array<bool, 512> currentKeystate_{ };
	};
}
