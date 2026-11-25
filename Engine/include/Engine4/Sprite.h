#pragma once
#include <Engine4/Component.h>
#include <Engine4/Transform.h>
#include <Engine4/Engine.h>
#include <Engine4/Renderer.h>
#include <memory>
#include <string>

namespace engine4 { class Texture; class Engine; }
namespace engine4 {
    class Sprite final : public engine4::Component {
    public:
        using Component::Component;
        std::string GetTypeName() const override { return "Sprite"; }
        void Render(engine4::Engine& engine);
        std::string texturePath;
        engine4::Vector2 size{64.0f, 64.0f};
        engine4::Color tint{};
        int layer = 0;
    private:
        std::shared_ptr<const engine4::Texture> texture_;
    };
}
