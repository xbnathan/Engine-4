#pragma once

#include <Engine4/Engine.h>
#include <Engine4/Rendering/Camera.h>

struct SDL_Window;

namespace engine4 
{
	class Texture;

	// rectangular area used for rendering
	struct Rect { float x = 0.0f, y = 0.0f, width = 0.0f, height = 0.0f; };

	// RGBA colour
	struct Color { std::uint8_t r = 255, g = 255, b = 255, a = 255; };

	// stores information needed to render sprite
	struct SpriteCommand 
	{
		std::shared_ptr<const Texture> texture;
		Rect rect;
		float rotation;
		engine4::Vector2 scale;
		int layer;
	};

	// handles rendering and manages sprite submission
	class ENGINE_API Renderer final 
	{
	public:

		explicit Renderer(SDL_Window* window);
		~Renderer();
		Renderer(const Renderer&) = delete;
		Renderer& operator=(const Renderer&) = delete;

		bool VsyncEnabled() const noexcept;

		// begins new rendering frame
		void BeginPass();

		void PresentFrame();	//Present rendered frame to screen

		// queue sprite for rendering at end of frame
		void Submit(SpriteCommand command);

		void DrawSpriteImmediate(const Texture& tex, Rect rect);

		void DrawSpriteImmediate(const Texture& tex, Rect rect, float roatation, Vector2 scale); //Draw a sprite immediately to the screen, without sorting or batching

		// create texture from image data supplied by resource system
		std::unique_ptr<Texture> CreateTexture(const std::vector<std::byte>& bytes, const std::string& extension);

		void SetCamera(Camera* camera);
		void ResetCamera();

		// reserve space at bottom of screen for console window
		void SetReservedBottomHeight(int height);

		void Clear(std::uint8_t red, std::uint8_t green, std::uint8_t blue);

		void Shutdown() noexcept;

	private:
		// The specifics of our engine implementation are hidden in Impl. 
		// This is useful for managing dependencies, which we don't want to expose in our header files.
		// https://en.cppreference.com/cpp/language/pimpl
		struct Impl;
		std::unique_ptr<Impl> impl_;
		SDL_Window* window = nullptr;

		// camera used to transform world positions into screen positions
		Camera* activeCamera = nullptr;
	};
}
