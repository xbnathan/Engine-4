#pragma once

#include <Engine4/Rendering/Renderer.h>

namespace engine4 
{
    class Texture; 
    class Engine;

    class SpriteComponent final : public engine4::Component 
    {
    public:
        using Component::Component;

        std::string GetTypeName() const override { return "Sprite"; }

        engine4::Vector2 GetSize() { return size; }

        // submits sprite for rendering using owner's world transform.
        void Render(engine4::Engine& engine);

        std::string texturePath;

        engine4::Vector2 size{ 64.0f, 64.0f };
        engine4::Color tint{};
        int layer = 0;

    private:
        // cached texture shared with resource manager.
        std::shared_ptr<const engine4::Texture> texture_;
    };
}
