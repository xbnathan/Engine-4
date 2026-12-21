#pragma once

#include <Engine4/Rendering/Texture.h>

class SDL_Texture;

namespace engine4 
{
    // provides SDL implementation of engine texture interface
    class TextureSDL final : public Texture
    {
    public:
        // takes ownership of supplied SDL texture
        TextureSDL(SDL_Texture* texture);
        ~TextureSDL() override;

        [[nodiscard]] int Width() const noexcept override;
        [[nodiscard]] int Height() const noexcept override;

        // provides access to underlying SDL texture for rendering
        [[nodiscard]] SDL_Texture* NativeTexture() const noexcept;

    private:
        SDL_Texture* texture_ = nullptr;
        int width_ = 0;
        int height_ = 0;
    };

}
