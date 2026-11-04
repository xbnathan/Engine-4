#include <Neo/Renderer.h>
#include <Neo/Texture.h>
#include <Neo/TextureSDL.h>
#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include <stdexcept>
namespace neo {

	struct Renderer::Impl {
        Impl(SDL_Window* window)
        {
            renderer.reset(SDL_CreateRenderer(window, nullptr));

            if (!renderer) {
                throw std::runtime_error(SDL_GetError());
            }

            if (!SDL_SetRenderVSync(renderer.get(), 1)) {
                throw std::runtime_error(SDL_GetError());
            }

            vsyncEnabled = true;
        }
		// Custom deleter for SDL_Renderer
		// We can't just delete the SDL_Renderer. SDL wants us to call SDL_DestroyRenderer, so we make a custom deleter here.
		struct RendererDeleter {
			void operator()(SDL_Renderer* renderer) const noexcept { SDL_DestroyRenderer(renderer); }
		};
		std::unique_ptr<SDL_Renderer, RendererDeleter> renderer;
		bool vsyncEnabled = false;
	};

	Renderer::Renderer(SDL_Window* window) : 
		impl_(std::make_unique<Impl>(window))
	{

	}
	Renderer::~Renderer() = default;

    bool Renderer::VsyncEnabled() const noexcept
    {
        return impl_->vsyncEnabled;
    }

    void Renderer::BeginFrame()
    {
        if (!SDL_SetRenderDrawColor(impl_->renderer.get(), 0, 0, 0, 255)) {
            throw std::runtime_error(SDL_GetError());
        }

        if (!SDL_RenderClear(impl_->renderer.get())) {
            throw std::runtime_error(SDL_GetError());
        }
    }

    void Renderer::PresentFrame()
    {
        SDL_RenderPresent(impl_->renderer.get());
    }

    std::unique_ptr<Texture> Renderer::CreateTexture(const std::vector<std::byte>& bytes)
    {
        // IMG_LoadTexture takes a real filename. 
        // A ZIP entry isn't a file on disk, so we let SDL_image read the bytes already supplied by the VFS.
        if (bytes.empty())
            throw std::runtime_error("Texture data is empty");
        SDL_IOStream* stream = SDL_IOFromConstMem(bytes.data(), bytes.size());
        if (!stream)
            throw std::runtime_error("Cannot create texture stream: " + std::string(SDL_GetError()));

        SDL_Texture* texture = IMG_LoadTexture_IO(impl_->renderer.get(), stream, true);

        if (!texture)
        {
            throw std::runtime_error(
                "Failed to create texture: " + std::string(SDL_GetError())
            );
        }

        // The wrapper takes ownership of the native texture, returning it through the abstract texture interface.
        return std::make_unique<TextureSDL>(texture);
    }

    void Renderer::DrawSpriteImmediate(const Texture& tex, Rect rect)
    {
        const auto* sdlTex = dynamic_cast<const TextureSDL*>(&tex);

        if (!sdlTex) {
            throw std::runtime_error(
                "Texture is not compatible with the SDL renderer");
        }

        SDL_FRect dstRect = {
            rect.x,
            rect.y,
            rect.width,
            rect.height
        };

        if (!SDL_RenderTexture(
            impl_->renderer.get(),
            sdlTex->NativeTexture(),
            nullptr,
            &dstRect)) {
            throw std::runtime_error(SDL_GetError());
        }
    }

    void Renderer::Clear(
        std::uint8_t red,
        std::uint8_t green,
        std::uint8_t blue)
    {
        if (!SDL_SetRenderDrawColor(
            impl_->renderer.get(), red, green, blue, 255)) {
            throw std::runtime_error(SDL_GetError());
        }

        if (!SDL_RenderClear(impl_->renderer.get())) {
            throw std::runtime_error(SDL_GetError());
        }
    }
}