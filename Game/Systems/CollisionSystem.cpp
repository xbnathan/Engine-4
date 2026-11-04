#include "CollisionSystem.h"
#include "../Components/CollisionComponent.h"
#include <Log.h>

namespace neogame {

    void CollisionSystem::Update(const std::vector<neo::GameObject*>& objects)
    {
        for (size_t i = 0; i < objects.size(); i++)
        {
            for (size_t j = i + 1; j < objects.size(); j++)
            {
                neo::GameObject* a = objects[i];
                neo::GameObject* b = objects[j];

                if (CheckCollision(a, b))
                {
                    // Collision detected!
                    LOG_INFO("Collision (Yay!) detected between GameObject {} and GameObject {}", static_cast<void*>(a), static_cast<void*>(b));
                }
            }
        }
    }

    bool CollisionSystem::CheckCollision(neo::GameObject* a, neo::GameObject* b) {

        auto* collisionA = a->GetComponent<neogame::CollisionComponent>();
        auto* collisionB = b->GetComponent<neogame::CollisionComponent>();

        auto* transformA = a->GetComponent<neo::Transform>();
        auto* transformB = b->GetComponent<neo::Transform>();

        if (!collisionA || !collisionB || !transformA || !transformB)
            return false;

        if (!collisionA->enabled || !collisionB->enabled)
            return false;

        neo::Vector2 posA = transformA->GetPosition() + collisionA->offset;
        neo::Vector2 posB = transformB->GetPosition() + collisionB->offset;

        neo::Vector2 sizeA = transformA->GetScale();
        neo::Vector2 sizeB = transformB->GetScale();

        return (
            posA.x < posB.x + sizeB.x && posA.x + sizeA.x > posB.x &&
            posA.y < posB.y + sizeB.y && posA.y + sizeA.y > posB.y
            );
    }

}