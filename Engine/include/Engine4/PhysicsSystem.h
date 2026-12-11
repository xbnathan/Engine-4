#pragma once

#include <box2d/box2d.h>
#include "engine4/Transform.h"

#include "engine4/PhysicsComponent.h"

namespace engine4
{
    class PhysicsSystem
    {
    public:

        PhysicsSystem();

        ~PhysicsSystem();

        void Update(float deltaTime);
        
        void CreateBoxBody(PhysicsComponent& physics, b2Vec2 position, b2Vec2 size);

        void DestroyBody(PhysicsComponent& physics);

        void SynchroniseTransform(const PhysicsComponent& physics, engine4::Transform& transform, b2Vec2 size);

        const std::vector<std::pair<PhysicsComponent*, PhysicsComponent*>>& GetContactEvents() const { return contactEvents; }

        void ClearContactEvents() noexcept;

        b2Vec2 GetPosition(const PhysicsComponent& physics) const;

        b2WorldId GetWorld() const;

    private:

        b2WorldId worldId = b2_nullWorldId;

        float accumulator = 0.0f;

        static constexpr float FIXED_TIME_STEP = 1.0f / 60.0f;

        std::vector<std::pair<PhysicsComponent*, PhysicsComponent*>> contactEvents;
    };
}