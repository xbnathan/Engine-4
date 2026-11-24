#include <Engine4/Sprite.h>
#include <Engine4/Transform.h>
#include <Engine4/GameObject.h>
#include <Engine4/Renderer.h>
#include <Engine4/ResourceManager.h>
#include <Log.h>

namespace engine4 {
    void Sprite::Render(engine4::Engine& engine)
    {
        if (!texture_)
        {
            LOG_INFO("Loading texture: {}", texturePath);
            texture_ = engine.Resources().LoadTexture(texturePath);
        }

        if (!texture_)
        {
            LOG_INFO("FAILED TO LOAD TEXTURE: {}", texturePath);
            return;
        }

        const Transform* transform = gameObject->GetComponent<Transform>();

        if (!transform)
        {
            LOG_INFO("No Transform found!");
            return;
        }

        const auto world = transform->World();

        LOG_INFO("Sprite position: X = {}, Y = {}",
            world.position.x,
            world.position.y);

        engine4::Rect rect{
            world.position.x,
            world.position.y,
            size.x,
            size.y
        };

        engine.Graphics().DrawSpriteImmediate(*texture_, rect);
    }
}
