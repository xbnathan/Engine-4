#pragma once

#include <Neo/Component.h>

namespace neogame {

    class TestComponent : public neo::Component
    {
    public:
        int updateCount = 0;

        void Update(float deltaTime) override
        {
            ++updateCount;
        }
    };

}
