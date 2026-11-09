#pragma once

#include <engine4/Texture.h>

class SDL_Texture;

namespace engine4 {

    class TextureSDL final : public Texture
    {
    public:
        TextureSDL(SDL_Texture* texture);
        ~TextureSDL() override;

        [[nodiscard]] int Width() const noexcept override;
        [[nodiscard]] int Height() const noexcept override;

        [[nodiscard]] SDL_Texture* NativeTexture() const noexcept;


    private:
        SDL_Texture* texture_ = nullptr;
        int width_ = 0;
        int height_ = 0;
    };

}