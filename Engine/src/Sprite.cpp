#include <Engine4/Sprite.h>
#include <Engine4/Transform.h>
#include <Engine4/GameObject.h>
#include <Engine4/Renderer.h>
#include <Engine4/ResourceManager.h>

namespace engine4 {
    void Sprite::Render(engine4::Engine& engine) {
        if (!texture_) {
            texture_ = engine.Resources().LoadTexture(texturePath);
        }
        const Transform* transform = gameObject->GetComponent<Transform>();
        if(transform)
        {
            const auto world = transform->World();
			engine4::Rect rect{ world.position.x, world.position.y, size.x, size.y };
            engine.Graphics().DrawSpriteImmediate(*texture_, rect);
        }
    }
}
