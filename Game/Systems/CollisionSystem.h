#pragma once

#include <vector>

#include "Neo/GameObject.h"

namespace neogame {

    class CollisionSystem
    {
    public:

        void Update(const std::vector<neo::GameObject*>& objects);

    private:

        bool CheckCollision(neo::GameObject* a, neo::GameObject* b);
    };

}
