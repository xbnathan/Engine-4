#pragma once

namespace engine4 {

    // provides an interface for graphics textures
    class Texture
    {
    public:
        virtual ~Texture() = default;

        [[nodiscard]] virtual int Width() const noexcept = 0;
        [[nodiscard]] virtual int Height() const noexcept = 0;

    protected:
        Texture() = default;

        Texture(const Texture&) = delete;
        Texture& operator=(const Texture&) = delete;

        Texture(Texture&&) = default;
        Texture& operator=(Texture&&) = default;
    };

}
