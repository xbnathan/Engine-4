#pragma once

#include "Neo/Component.h"
#include "Neo/GameObject.h"
#include "Neo/Transform.h"

namespace neogame {

    class PlayerController : public neo::Component
    {
    private:
        neo::Transform* transform = nullptr;

        bool moveUp = false;
        bool moveDown = false;
        bool moveLeft = false;
        bool moveRight = false;

        float moveSpeed = 200.0f;

    public:
        void Start() override
        {
            if (gameObject)
                transform = gameObject->GetComponent<neo::Transform>();
        }

        void Update(float deltaTime) override
        {
            if (!transform)
                return;

            neo::Vector2 position = transform->GetPosition();

            if (moveUp)    position.y -= moveSpeed * deltaTime;
            if (moveDown)  position.y += moveSpeed * deltaTime;
            if (moveLeft)  position.x -= moveSpeed * deltaTime;
            if (moveRight) position.x += moveSpeed * deltaTime;

            transform->SetPosition(position);
        }

        void SetMovementInput(bool up, bool down, bool left, bool right)
        {
            moveUp = up;
            moveDown = down;
            moveLeft = left;
            moveRight = right;
        }

        void SetMoveSpeed(float speed)
        {
            if (speed >= 0.0f)
                moveSpeed = speed;
        }

        float GetMoveSpeed()
        {
            return moveSpeed;
        }
    };

}