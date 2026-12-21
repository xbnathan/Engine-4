#include <Engine4/Rendering/SpriteComponent.h>
#include <Engine4/Rendering/ResourceManager.h>

namespace engine4 
{
    void SpriteComponent::Render(engine4::Engine& engine)
    {
        // load texture when first rendered and reuse it on subsequent frames.
        if (!texture_)
        {
            texture_ = engine.Resources().LoadTexture(texturePath);
        }

        const Transform* transform = Owner().GetComponent<Transform>();

        if (!transform)
        {
            throw std::runtime_error("SpriteComponent requires a Transform component.");
        }

        // retrieve combined world transform including parent transforms
        const auto world = transform->World();

        engine4::Rect rect{
            world.position.x,
            world.position.y,
            size.x,
            size.y
        };

        // submit sprite for rendering with world rotation scale and draw layer
        engine.Graphics().Submit(engine4::SpriteCommand{ texture_, rect, world.rotation, world.scale, layer });
    }
}
