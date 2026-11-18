#pragma once
#include <Engine4/Engine.h>
#include <Engine4/Camera.h>
#include <Engine4/Transform.h>

#include <memory>
#include <string>
#include <vector>
#include <unordered_map>
#include <cstdint>

struct SDL_Window;

namespace engine4 {

	class Texture;

	struct Rect {
		float x = 0.0f, y = 0.0f, width = 0.0f, height = 0.0f;
	};

	struct Color {
		std::uint8_t r = 255, g = 255, b = 255, a = 255;
	};

	struct SpriteCommand {
		std::shared_ptr<const Texture> texture;
		Rect rect;
		float rotation;
		engine4::Vector2 scale;
		Color tint;
		int layer;
	};

	class ENGINE_API Renderer final {
	public:

		explicit Renderer(SDL_Window* window);
		~Renderer();
		Renderer(const Renderer&) = delete;
		Renderer& operator=(const Renderer&) = delete;

		bool VsyncEnabled() const noexcept;

		void BeginFrame();		//Clear the previous frame and prepare for rendering the next frame	
		void BeginPass();
		void PresentFrame();	//Present the rendered frame to the screen

		void Submit(SpriteCommand command);

		void DrawSpriteImmediate(const Texture& tex, Rect rect, Color tint);
		void DrawSpriteImmediate(const Texture& tex, Rect rect); //Draw a sprite immediately to the screen, without sorting or batching

		std::unique_ptr<Texture> CreateTexture(const std::vector<std::byte>& bytes);

		void SetCamera(Camera* camera);
		void ResetCamera();

		void Clear(std::uint8_t red, std::uint8_t green, std::uint8_t blue);

		void Shutdown() noexcept;

	private:
		// The specifics of our engine implementation are hidden in Impl. 
		// This is useful for managing dependencies, which we don't want to expose in our header files.
		// https://en.cppreference.com/cpp/language/pimpl
		struct Impl;
		std::unique_ptr<Impl> impl_;

		SDL_Window* window = nullptr;
		Camera* activeCamera = nullptr;
	};
}