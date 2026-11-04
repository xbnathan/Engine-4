#pragma once
#include <Neo/Engine.h>
#include <array>
namespace neo {

	enum class Key
	{
		Left,
		Right,
		Up,
		Down,
		Space,
		Escape
	};

	class ENGINE_API Input final {
	public:
		void Update() noexcept;

		bool IsKeyDown(Key key) const noexcept;

		bool IsKeyPressed(Key key) const noexcept;
		bool IsKeyReleased(Key key) const noexcept;

	private:
		std::array<bool, 512> prevKeystate_{ };
	};
}
