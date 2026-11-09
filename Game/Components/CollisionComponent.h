#pragma once

#include "engine4/Component.h"
#include "engine4/Transform.h"

namespace engine4game {

    class CollisionComponent : public engine4::Component
    {
    public:

        engine4::Vector2 size = { 32.0f, 32.0f };
        engine4::Vector2 offset = { 0.0f, 0.0f };

        bool enabled = true;
        bool isTrigger = false;
    };

}