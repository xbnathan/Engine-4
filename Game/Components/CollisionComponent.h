#pragma once

#include "Neo/Component.h"
#include "Neo/Transform.h"

namespace neogame {

    class CollisionComponent : public neo::Component
    {
    public:

        neo::Vector2 size = { 32.0f, 32.0f };
        neo::Vector2 offset = { 0.0f, 0.0f };

        bool enabled = true;
        bool isTrigger = false;
    };

}