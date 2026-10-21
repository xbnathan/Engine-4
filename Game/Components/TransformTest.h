#pragma once

#include <Neo/Component.h>
#include <Neo/GameObject.h>
#include <Neo/Transform.h>

namespace neogame {

    class TransformTest : public neo::Component
    {
    private:
        neo::Transform* transform = nullptr;

    public:
        void Start() override
        {
            if (gameObject)
                transform = gameObject->GetComponent<neo::Transform>();
        }

        void Update(float deltaTime) override
        {
            if (transform)
            {
                neo::Vector2 position = transform->GetPosition();
                position.x += 1.0f * deltaTime;
                transform->SetPosition(position);
            }
        }
    };

}