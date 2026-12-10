#include "CollisionSystem.h"
#include "Engine4Game/Components/CollisionComponent.h"
#include <Log.h>

namespace engine4game {

    void CollisionSystem::Update(const std::vector<engine4::GameObject*>& objects)
    {
        for (size_t i = 0; i < objects.size(); i++)
        {
            for (size_t j = i + 1; j < objects.size(); j++)
            {
                engine4::GameObject* a = objects[i];
                engine4::GameObject* b = objects[j];

                if (CheckCollision(a, b))
                {
                    // Collision detected!
                    LOG_INFO("Collision (Yay!) detected between GameObject {} and GameObject {}", static_cast<void*>(a), static_cast<void*>(b));
                }
            }
        }
    }

    bool CollisionSystem::CheckCollision(engine4::GameObject* a, engine4::GameObject* b) {

        auto* collisionA = a->GetComponent<engine4game::CollisionComponent>();
        auto* collisionB = b->GetComponent<engine4game::CollisionComponent>();

        auto* transformA = a->GetComponent<engine4::Transform>();
        auto* transformB = b->GetComponent<engine4::Transform>();

        if (!collisionA || !collisionB || !transformA || !transformB)
            return false;

        if (!collisionA->enabled || !collisionB->enabled)
            return false;

        engine4::Vector2 posA = transformA->GetPosition() + collisionA->offset;
        engine4::Vector2 posB = transformB->GetPosition() + collisionB->offset;

        engine4::Vector2 sizeA = transformA->GetScale();
        engine4::Vector2 sizeB = transformB->GetScale();

        return (
            posA.x < posB.x + sizeB.x && posA.x + sizeA.x > posB.x &&
            posA.y < posB.y + sizeB.y && posA.y + sizeA.y > posB.y
            );
    }

}