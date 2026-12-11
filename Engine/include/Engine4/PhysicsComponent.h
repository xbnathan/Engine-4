#pragma once

#include "Component.h"
#include <box2d/box2d.h>

namespace engine4
{
    class PhysicsComponent : public Component
    {
    public:
        explicit PhysicsComponent(GameObject& owner) : Component(owner) {}

        std::string GetTypeName() const override { return "PhysicsComponent"; }

        b2BodyType bodyType = b2_dynamicBody;

        float density = 1.0f;
        float friction = 0.3f;
        float restitution = 0.0f;

        bool fixedRotation = false;
        bool isSensor = false;

        b2BodyId bodyId = b2_nullBodyId;
    };
}