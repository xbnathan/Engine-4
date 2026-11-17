#pragma once
#include <engine4/Engine.h>
#include <engine4/Camera.h>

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

	class ENGINE_API Renderer final {
	public:

		explicit Renderer(SDL_Window* window);
		~Renderer();
		Renderer(const Renderer&) = delete;
		Renderer& operator=(const Renderer&) = delete;

		bool VsyncEnabled() const noexcept;

		void BeginFrame();		//Clear the previous frame and prepare for rendering the next frame	
		void PresentFrame();	//Present the rendered frame to the screen

		void DrawSpriteImmediate(const Texture& tex, Rect rect); //Draw a sprite immediately to the screen, without sorting or batching

		std::unique_ptr<Texture> CreateTexture(const std::vector<std::byte>& bytes);

		void SetCamera(Camera* camera);
		void ResetCamera();

		void Clear(std::uint8_t red, std::uint8_t green, std::uint8_t blue);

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