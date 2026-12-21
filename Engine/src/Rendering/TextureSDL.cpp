#include <Engine4/Rendering/TextureSDL.h>
#include <SDL3/SDL.h>
#include <stdexcept>

namespace engine4 
{
    TextureSDL::TextureSDL(SDL_Texture* texture) : texture_(texture)
    {
        if (!texture_) 
            throw std::runtime_error(SDL_GetError());

        // retrieve dimensions of underlying SDL texture
        float width = 0.0f;
        float height = 0.0f;

        if (!SDL_GetTextureSize(texture_, &width, &height))
            throw std::runtime_error(SDL_GetError());

        // store texture dimensions as integers
        width_ = static_cast<int>(width);
        height_ = static_cast<int>(height);
    }

    TextureSDL::~TextureSDL()
    {
        // release SDL texture when this object is destroyed
        if (texture_)
            SDL_DestroyTexture(texture_);
    }

    int TextureSDL::Width() const noexcept
    {
        return width_;
    }

    int TextureSDL::Height() const noexcept
    {
        return height_;
    }

    SDL_Texture* TextureSDL::NativeTexture() const noexcept
    {
        return texture_;
    }

}
