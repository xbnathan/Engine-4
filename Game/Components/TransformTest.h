#pragma once

#include <engine4/Component.h>
#include <engine4/GameObject.h>
#include <engine4/Transform.h>

namespace engine4game {

    class TransformTest : public engine4::Component
    {
    private:
        engine4::Transform* transform = nullptr;

    public:
        void Start() override
        {
            if (gameObject)
                transform = gameObject->GetComponent<engine4::Transform>();
        }

        void Update(float deltaTime) override
        {
            if (transform)
            {
                engine4::Vector2 position = transform->GetPosition();
                position.x += 1.0f * deltaTime;
                transform->SetPosition(position);
            }
        }
    };

}