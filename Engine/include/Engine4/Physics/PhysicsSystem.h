#pragma once

#include "Engine4/Transform.h"
#include "Engine4/Physics/PhysicsComponent.h"

#include <box2d/box2d.h>

namespace engine4
{
    // manages physics world and interactions between physics bodies
    class PhysicsSystem
    {
    public:

        PhysicsSystem();

        ~PhysicsSystem();

        // physics simulation using fixed time steps
        void Update(float deltaTime);

        // create box shaped physics body
        void CreateBoxBody(PhysicsComponent& physics, b2Vec2 position, b2Vec2 size);

        void DestroyBody(PhysicsComponent& physics);

        // updates game object's transform using physics body
        void SynchroniseTransform(const PhysicsComponent& physics, engine4::Transform& transform, b2Vec2 size);

        // returns contact events generated during latest update
        std::vector<b2ContactData> GetContactData(const PhysicsComponent& physics) const;
        const std::vector<std::pair<PhysicsComponent*, PhysicsComponent*>>& GetContactEvents() const { return contactEvents; }
        const std::vector<std::pair<PhysicsComponent*, PhysicsComponent*>>& GetContactEndEvents() const { return contactEndEvents; }

        void ClearContactEvents() noexcept;

        b2Vec2 GetPosition(const PhysicsComponent& physics) const;

        void SetPosition(PhysicsComponent& physics, Transform& transform, b2Vec2 position, b2Vec2 size);

        b2WorldId GetWorld() const;

        void SetVelocity(const PhysicsComponent& physics, b2Vec2 velocity);

    private:

        // handle to Box2D physics world
        b2WorldId worldId = b2_nullWorldId;

        // accumulates time until next fixed physics step
        float accumulator = 0.0f;

        // physics simulation update interval
        static constexpr float FIXED_TIME_STEP = 1.0f / 60.0f;

        // stores collision and sensor events
        std::vector<std::pair<PhysicsComponent*, PhysicsComponent*>> contactEvents;
        std::vector<std::pair<PhysicsComponent*, PhysicsComponent*>> contactEndEvents;
    };
}
