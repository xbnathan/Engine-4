#pragma once

#include <engine4/Component.h>

namespace engine4game {

    class TestComponent : public engine4::Component
    {
    public:
        int updateCount = 0;

        void Update(float deltaTime) override
        {
            ++updateCount;
        }
    };

}
