#pragma once

#include <vector>

#include "engine4/GameObject.h"

namespace engine4game {

    class CollisionSystem
    {
    public:

        void Update(const std::vector<engine4::GameObject*>& objects);

    private:

        bool CheckCollision(engine4::GameObject* a, engine4::GameObject* b);
    };

}
