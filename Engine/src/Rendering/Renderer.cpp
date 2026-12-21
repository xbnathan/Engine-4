#include <Engine4/Rendering/Renderer.h>
#include <Engine4/Rendering/TextureSDL.h>
#include <SDL3_image/SDL_image.h>
#include "imgui_impl_sdl3.h"
#include "imgui_impl_sdlrenderer3.h"

namespace engine4 
{
    // convert 8-bit colour into SDL's floating point colour format
    SDL_FColor SdlColor(Color color) 
    {
        constexpr float scale = 1.0f / 255.0f;
        return { color.r * scale, color.g * scale, color.b * scale, color.a * scale };
    }

    struct Renderer::Impl 
    {
        Impl(SDL_Window* window)
        {
            // create SDL renderer for window
            renderer.reset(SDL_CreateRenderer(window, nullptr));

            if (!renderer)
                throw std::runtime_error(SDL_GetError());
           

            // enable vsync
            if (!SDL_SetRenderVSync(renderer.get(), 1)) 
                throw std::runtime_error(SDL_GetError());

            vsyncEnabled = true;

            // start ImGui and connect it to SDL
            IMGUI_CHECKVERSION();
            ImGui::CreateContext();

            ImGui_ImplSDL3_InitForSDLRenderer(window, renderer.get());
            ImGui_ImplSDLRenderer3_Init(renderer.get());
        }

        // Custom deleter for SDL_Renderer
        // We can't just delete the SDL_Renderer. SDL wants us to call SDL_DestroyRenderer, so we make a custom deleter here.
        struct RendererDeleter 
        {
            void operator()(SDL_Renderer* renderer) const noexcept { SDL_DestroyRenderer(renderer); }
        };

        std::unique_ptr<SDL_Renderer, RendererDeleter> renderer;

        bool vsyncEnabled = false;

        // stores sprites waiting to be rendered
        std::vector<SpriteCommand> renderQueue;

        // height reserved for console window at bottom of screen
        int reservedBottomHeight = 0;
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
        // start new ImGui frame
        ImGui_ImplSDLRenderer3_NewFrame();
        ImGui_ImplSDL3_NewFrame();
        ImGui::NewFrame();

        // clear previous frame's sprite commands
        impl_->renderQueue.clear();

        // retrieve current render output dimensions
        int screenWidth, screenHeight;
        SDL_GetRenderOutputSize(impl_->renderer.get(), &screenWidth, &screenHeight);

        // exclude reserved UI area from game viewport
        SDL_Rect gameViewport = { 0, 0, screenWidth, std::max(1, screenHeight - impl_->reservedBottomHeight) };

        SDL_SetRenderViewport(impl_->renderer.get(), &gameViewport);

        // clear frame using default background colour
        SDL_SetRenderDrawColor(impl_->renderer.get(), 100, 149, 237, 255);
        SDL_RenderClear(impl_->renderer.get());
    }

    void Renderer::PresentFrame()
    {
        // sort sprites by layer while preserving submission order for matching layers
        const auto sortFunction = [](const SpriteCommand& a, const SpriteCommand& b) { return a.layer < b.layer; };
        std::stable_sort(impl_->renderQueue.begin(), impl_->renderQueue.end(), sortFunction);

        // draw all queued sprites in layer order
        for (const auto& command : impl_->renderQueue) {
            DrawSpriteImmediate(*command.texture, command.rect, command.rotation, command.scale);
        }

        // restore full viewport before rendering UI
        SDL_SetRenderViewport(impl_->renderer.get(), nullptr);

        // render ImGui on top of game scene
        ImGui::Render();

        ImGui_ImplSDLRenderer3_RenderDrawData(ImGui::GetDrawData(), impl_->renderer.get());

        // present completed frame
        SDL_RenderPresent(impl_->renderer.get());
    }

    void Renderer::Submit(SpriteCommand command) 
    {
        // add sprite to queue for later rendering
        impl_->renderQueue.push_back(std::move(command));
    }

    std::unique_ptr<Texture> Renderer::CreateTexture(const std::vector<std::byte>& bytes, const std::string& extension)
    {
        // IMG_LoadTexture takes a real filename.
        // A ZIP entry isn't a file on disk, so we let SDL_image read the bytes already supplied by the VFS.
        if (bytes.empty())
            throw std::runtime_error("Texture data is empty");

        // create SDL input stream from supplied image data
        SDL_IOStream* stream = SDL_IOFromConstMem(bytes.data(), bytes.size());

        if (!stream)
            throw std::runtime_error("Cannot create texture stream: " + std::string(SDL_GetError()));

        // load image using file extension to identify format
        SDL_Texture* texture = IMG_LoadTextureTyped_IO(impl_->renderer.get(), stream, true, extension.c_str());

        if (!texture)
        {
            throw std::runtime_error("Failed to create texture: " + std::string(SDL_GetError()));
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

    void Renderer::SetReservedBottomHeight(int height)
    {
        // prevent reserved area from having negative height
        impl_->reservedBottomHeight = std::max(0, height);
    }

    void Renderer::DrawSpriteImmediate(const Texture& tex, Rect rect) 
    {
        // use default rotation and scale when none are provided
        DrawSpriteImmediate(tex, rect, 0.0f, { 1.0f, 1.0f });
    }

    void Renderer::DrawSpriteImmediate(const Texture& tex, Rect rect, float rotation, Vector2 scale)
    {
        // ensure texture is compatible with SDL renderer
        const auto* sdlTex = dynamic_cast<const TextureSDL*>(&tex);

        if (!sdlTex) 
        {
            throw std::runtime_error("Texture is not compatible with the SDL renderer");
        }

        // calculate final sprite dimensions using scale
        const float w = rect.width * scale.x;
        const float h = rect.height * scale.y;

        SDL_FRect dstRect = 
        {
            rect.x,
            rect.y,
            w,
            h
        };

        if (activeCamera)
        {
            // retrieve active camera position and zoom
            const Vector2& cameraPos = activeCamera->GetPosition();
            float zoom = activeCamera->GetZoom();

            int screenWidth, screenHeight;

            SDL_GetRenderOutputSize(impl_->renderer.get(), &screenWidth, &screenHeight);
            screenHeight -= impl_->reservedBottomHeight;

            // convert world coordinates into screen coordinates relative to camera
            dstRect.x = (rect.x - cameraPos.x) * zoom + screenWidth / 2.0f;
            dstRect.y = (rect.y - cameraPos.y) * zoom + screenHeight / 2.0f;

            // apply camera zoom to sprite dimensions
            dstRect.w *= zoom;
            dstRect.h *= zoom;
        }

        // draw texture using specified rotation
        if (!SDL_RenderTextureRotated(impl_->renderer.get(), sdlTex->NativeTexture(), nullptr, &dstRect, rotation, nullptr, SDL_FLIP_NONE))
        {
            throw std::runtime_error(SDL_GetError());
        }
    }

    void Renderer::Clear(std::uint8_t red, std::uint8_t green, std::uint8_t blue)
    {
        // set colour used to clear renderer
        if (!SDL_SetRenderDrawColor(impl_->renderer.get(), red, green, blue, 255)) 
        {
            throw std::runtime_error(SDL_GetError());
        }

        // clear current render target
        if (!SDL_RenderClear(impl_->renderer.get())) 
        {
            throw std::runtime_error(SDL_GetError());
        }
    }

    void Renderer::Shutdown() noexcept 
    {
        // release SDL renderer
        impl_->renderer.reset();
    }
}
