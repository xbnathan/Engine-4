#include "Engine4/PhysicsSystem.h"

#include <box2d/box2d.h>
#include <iostream>

namespace engine4
{
    PhysicsSystem::PhysicsSystem()
    {
        b2WorldDef worldDef = b2DefaultWorldDef();

        worldDef.gravity = { 0.0f, 200.0f };

        worldId = b2CreateWorld(&worldDef);
    }

    PhysicsSystem::~PhysicsSystem()
    {
        if (b2World_IsValid(worldId))
            b2DestroyWorld(worldId);
    }

    void PhysicsSystem::Update(float deltaTime)
    {
        contactEvents.clear();

        accumulator += deltaTime;

        while (accumulator >= FIXED_TIME_STEP)
        {
            b2World_Step(worldId, FIXED_TIME_STEP, 4);

            b2ContactEvents events = b2World_GetContactEvents(worldId);

            for (int i = 0; i < events.beginCount; i++)
            {
                auto& event = events.beginEvents[i];

                b2BodyId bodyA = b2Shape_GetBody(event.shapeIdA);
                b2BodyId bodyB = b2Shape_GetBody(event.shapeIdB);

                auto* physicsA = static_cast<PhysicsComponent*>(b2Body_GetUserData(bodyA));
                auto* physicsB = static_cast<PhysicsComponent*>(b2Body_GetUserData(bodyB));

                if (physicsA && physicsB)
                    contactEvents.push_back({ physicsA, physicsB });
            }

            b2SensorEvents sensorEvents = b2World_GetSensorEvents(worldId);

            for (int i = 0; i < sensorEvents.beginCount; i++)
            {
                auto& event = sensorEvents.beginEvents[i];

                b2BodyId bodyA = b2Shape_GetBody(event.sensorShapeId);
                b2BodyId bodyB = b2Shape_GetBody(event.visitorShapeId);

                auto* physicsA = static_cast<PhysicsComponent*>(b2Body_GetUserData(bodyA));
                auto* physicsB = static_cast<PhysicsComponent*>(b2Body_GetUserData(bodyB));

                if (physicsA && physicsB)
                    contactEvents.push_back({ physicsA, physicsB });
            }

            accumulator -= FIXED_TIME_STEP;
        }
    }

    void PhysicsSystem::CreateBoxBody(PhysicsComponent& physics, b2Vec2 position, b2Vec2 size)
    {
        if (b2Body_IsValid(physics.bodyId))
            return;

        b2BodyDef bodyDef = b2DefaultBodyDef();

        bodyDef.type = physics.bodyType;

        bodyDef.position = {position.x + size.x * 0.5f, position.y + size.y * 0.5f};

        bodyDef.userData = &physics;
        physics.bodyId = b2CreateBody(worldId, &bodyDef);

        b2Polygon box = b2MakeBox(size.x * 0.5f, size.y * 0.5f);

        b2ShapeDef shapeDef = b2DefaultShapeDef();

        shapeDef.density = physics.density;
        shapeDef.material.friction = physics.friction;
        shapeDef.material.restitution = physics.restitution;
        shapeDef.enableContactEvents = true;
        shapeDef.isSensor = physics.isSensor;
        shapeDef.enableSensorEvents = true;

        b2CreatePolygonShape(physics.bodyId, &shapeDef, &box);
    }

    void PhysicsSystem::DestroyBody(PhysicsComponent& physics)
    {
        if (!b2Body_IsValid(physics.bodyId))
            return;

        b2DestroyBody(physics.bodyId);

        physics.bodyId = b2_nullBodyId;
    }

    void PhysicsSystem::SynchroniseTransform(const PhysicsComponent& physics, engine4::Transform& transform, b2Vec2 size)
    {
        if (!b2Body_IsValid(physics.bodyId))
            return;

        if (physics.bodyType != b2_dynamicBody)
            return;

        b2Vec2 position = b2Body_GetPosition(physics.bodyId);

        transform.SetPosition({position.x - size.x * 0.5f, position.y - size.y * 0.5f});
    }

    void PhysicsSystem::ClearContactEvents() noexcept
    {
        contactEvents.clear();
    }

    b2Vec2 PhysicsSystem::GetPosition(const PhysicsComponent& physics) const
    {
        if (!b2Body_IsValid(physics.bodyId))
            return { 0.0f, 0.0f };

        return b2Body_GetPosition(physics.bodyId);
    }

    b2WorldId PhysicsSystem::GetWorld() const
    {
        return worldId;
    }
}