#include "Engine4/PhysicsSystem.h"

namespace engine4
{
    PhysicsSystem::PhysicsSystem()
    {
        // create physics world with default settings
        b2WorldDef worldDef = b2DefaultWorldDef();

        // set downward gravity for the world
        worldDef.gravity = { 0.0f, 200.0f };

        worldId = b2CreateWorld(&worldDef);
    }

    PhysicsSystem::~PhysicsSystem()
    {
        // destroy physics world if it's still valid
        if (b2World_IsValid(worldId))
            b2DestroyWorld(worldId);
    }

    void PhysicsSystem::Update(float deltaTime)
    {
        // clear contact events from previous update
        contactEvents.clear();

        // accumulate elapsed time for fixed physics steps
        accumulator += deltaTime;

        while (accumulator >= FIXED_TIME_STEP)
        {
            // advance physics simulation
            b2World_Step(worldId, FIXED_TIME_STEP, 4);

            // retrieve collision events generated during physics step
            b2ContactEvents events = b2World_GetContactEvents(worldId);

            // process newly started contacts
            for (int i = 0; i < events.beginCount; i++)
            {
                auto& event = events.beginEvents[i];

                // retrieve bodies involved in collision
                b2BodyId bodyA = b2Shape_GetBody(event.shapeIdA);
                b2BodyId bodyB = b2Shape_GetBody(event.shapeIdB);

                // retrieve physics components stored on each body
                auto* physicsA = static_cast<PhysicsComponent*>(b2Body_GetUserData(bodyA));
                auto* physicsB = static_cast<PhysicsComponent*>(b2Body_GetUserData(bodyB));

                // only store events where both bodies have physics components
                if (physicsA && physicsB)
                    contactEvents.push_back({ physicsA, physicsB });
            }

            // retrieve sensor events generated during physics step
            b2SensorEvents sensorEvents = b2World_GetSensorEvents(worldId);

            // process newly started sensor overlaps
            for (int i = 0; i < sensorEvents.beginCount; i++)
            {
                auto& event = sensorEvents.beginEvents[i];

                // retrieve bodies involved in sensor overlap
                b2BodyId bodyA = b2Shape_GetBody(event.sensorShapeId);
                b2BodyId bodyB = b2Shape_GetBody(event.visitorShapeId);

                // retrieve physics components stored on each body
                auto* physicsA = static_cast<PhysicsComponent*>(b2Body_GetUserData(bodyA));
                auto* physicsB = static_cast<PhysicsComponent*>(b2Body_GetUserData(bodyB));

                // only store events where both bodies have physics components
                if (physicsA && physicsB)
                    contactEvents.push_back({ physicsA, physicsB });
            }

            // subtract completed physics step from accumulator
            accumulator -= FIXED_TIME_STEP;
        }
    }

    void PhysicsSystem::CreateBoxBody(PhysicsComponent& physics, b2Vec2 position, b2Vec2 size)
    {
        // avoid creating body if one already exists
        if (b2Body_IsValid(physics.bodyId))
            return;

        // configure physics body
        b2BodyDef bodyDef = b2DefaultBodyDef();

        bodyDef.type = physics.bodyType;

        // position body at centre of box
        bodyDef.position = { position.x + size.x * 0.5f, position.y + size.y * 0.5f };

        // store reference to component for collision event handling
        bodyDef.userData = &physics;
        physics.bodyId = b2CreateBody(worldId, &bodyDef);
        bodyDef.motionLocks.angularZ = physics.fixedRotation;

        // create a box shape using half the supplied dimensions
        b2Polygon box = b2MakeBox(size.x * 0.5f, size.y * 0.5f);

        // configure shape's physical properties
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

        // destroy Box2D body and reset handle
        b2DestroyBody(physics.bodyId);

        physics.bodyId = b2_nullBodyId;
    }

    void PhysicsSystem::SynchroniseTransform(const PhysicsComponent& physics, engine4::Transform& transform, b2Vec2 size)
    {
        if (!b2Body_IsValid(physics.bodyId))
            return;

        // only dynamic bodies are used to update game object's transform
        if (physics.bodyType != b2_dynamicBody)
            return;

        // convert body centre position back to object's top-left position
        b2Vec2 position = b2Body_GetPosition(physics.bodyId);

        transform.SetWorldPosition({ position.x - size.x * 0.5f, position.y - size.y * 0.5f });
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

    //void PhysicsSystem::SetPosition(const Transform* transform, engine4::Vector2 position, b2Vec2 size)
    //{
    //    b2BodyDef bodyDef = 
    //    bodyDef.position = { position.x + size.x * 0.5f, position.y + size.y * 0.5f };
    //}

    b2WorldId PhysicsSystem::GetWorld() const
    {
        return worldId;
    }

    void PhysicsSystem::SetVelocity(const PhysicsComponent& physics, b2Vec2 velocity)
    {
        if (!b2Body_IsValid(physics.bodyId))
            return;

        b2Body_SetLinearVelocity(physics.bodyId, velocity);
    }
}
