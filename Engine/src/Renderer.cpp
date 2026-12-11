#include <engine4/Renderer.h>
#include <engine4/Texture.h>
#include <engine4/TextureSDL.h>
#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include <stdexcept>
#include "imgui.h"
#include "imgui_impl_sdl3.h"
#include "imgui_impl_sdlrenderer3.h"
#include <Log.h>
namespace engine4 {

    SDL_FColor SdlColor(Color color) {
        constexpr float scale = 1.0f / 255.0f;
        return { color.r * scale, color.g * scale, color.b * scale, color.a * scale };
    }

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

            IMGUI_CHECKVERSION();
            ImGui::CreateContext();
           
            ImGui_ImplSDL3_InitForSDLRenderer(window, renderer.get());
            ImGui_ImplSDLRenderer3_Init(renderer.get());
        }
		// Custom deleter for SDL_Renderer
		// We can't just delete the SDL_Renderer. SDL wants us to call SDL_DestroyRenderer, so we make a custom deleter here.
		struct RendererDeleter {
			void operator()(SDL_Renderer* renderer) const noexcept { SDL_DestroyRenderer(renderer); }
		};
		std::unique_ptr<SDL_Renderer, RendererDeleter> renderer;
        bool vsyncEnabled = false;
        std::vector<SpriteCommand> renderQueue;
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

    void Renderer::BeginPass()
    {
        ImGui_ImplSDLRenderer3_NewFrame();
        ImGui_ImplSDL3_NewFrame();
        ImGui::NewFrame();

        impl_->renderQueue.clear();
        SDL_SetRenderDrawColor(impl_->renderer.get(), 100, 149, 237, 255);
        SDL_RenderClear(impl_->renderer.get());
    }

    void Renderer::PresentFrame()
    {
        //Comparison function for sorting the sprite commands by layer.
        const auto sortFunction = [](const SpriteCommand& a, const SpriteCommand& b) { return a.layer < b.layer; };
        std::stable_sort(impl_->renderQueue.begin(), impl_->renderQueue.end(), sortFunction);

        for (const auto& command : impl_->renderQueue) {
            DrawSpriteImmediate(*command.texture, command.rect, command.rotation, command.scale, command.tint);
        }

        ImGui::Render();

        ImGui_ImplSDLRenderer3_RenderDrawData(ImGui::GetDrawData(), impl_->renderer.get());

        SDL_RenderPresent(impl_->renderer.get());
    }

    void Renderer::Submit(SpriteCommand command) {
        impl_->renderQueue.push_back(std::move(command));
    }

    std::unique_ptr<Texture> Renderer::CreateTexture(const std::vector<std::byte>& bytes, const std::string& extension)
    {
        // IMG_LoadTexture takes a real filename.
        // A ZIP entry isn't a file on disk, so we let SDL_image read the bytes already supplied by the VFS.
        if (bytes.empty())
            throw std::runtime_error("Texture data is empty");
        SDL_IOStream* stream = SDL_IOFromConstMem(bytes.data(), bytes.size());
        if (!stream)
            throw std::runtime_error("Cannot create texture stream: " + std::string(SDL_GetError()));

        SDL_Texture* texture = IMG_LoadTextureTyped_IO(impl_->renderer.get(), stream, true, extension.c_str());

        if (!texture)
        {
            throw std::runtime_error(
                "Failed to create texture: " + std::string(SDL_GetError())
            );
        }

        // The wrapper takes ownership of the native texture, returning it through the abstract texture interface.
        return std::make_unique<TextureSDL>(texture);
    }

    void Renderer::SetCamera(Camera* camera)
    {
        activeCamera = camera;
    }

    void Renderer::ResetCamera()
    {
        activeCamera = nullptr;
    }

    void Renderer::DrawSpriteImmediate(const Texture& tex, Rect rect, Color tint) {
        DrawSpriteImmediate(tex, rect, 0.0f, {1.0f, 1.0f}, tint);
    }

    void Renderer::DrawSpriteImmediate(const Texture& tex, Rect rect, float rotation, Vector2 scale, Color tint)
    {
        const auto* sdlTex = dynamic_cast<const TextureSDL*>(&tex);

        if (!sdlTex) {
            throw std::runtime_error("Texture is not compatible with the SDL renderer");
        }

        const float w = rect.width * scale.x;
        const float h = rect.height * scale.y;

        SDL_FRect dstRect = {
            rect.x,
            rect.y,
            w,
            h
        };

        if (activeCamera)
        {
            const Vector2& cameraPos = activeCamera->GetPosition();
            float zoom = activeCamera->GetZoom();

            int screenWidth, screenHeight;

            SDL_GetRenderOutputSize(impl_->renderer.get(), &screenWidth, &screenHeight);

            dstRect.x = (rect.x - cameraPos.x) * zoom + screenWidth / 2.0f;
            dstRect.y = (rect.y - cameraPos.y) * zoom + screenHeight / 2.0f;

            dstRect.w *= zoom;
            dstRect.h *= zoom;
        }

        if (!SDL_RenderTexture(impl_->renderer.get(), sdlTex->NativeTexture(), nullptr, &dstRect))
        {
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

    void Renderer::Shutdown() noexcept {
        impl_->renderer.reset();
    }
}