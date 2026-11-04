#pragma once
#include <cmath>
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

            neo::Vector2 direction{ 0.0f, 0.0f };

            if (moveUp)    direction.y -= 1.0f;
            if (moveDown)  direction.y += 1.0f;
            if (moveLeft)  direction.x -= 1.0f;
            if (moveRight) direction.x += 1.0f;

            float length = std::sqrt(direction.x * direction.x + direction.y * direction.y);

            if (length > 0.0f)
            {
                direction.x /= length;
                direction.y /= length;
            }

            neo::Vector2 position = transform->GetPosition();

            position.x += direction.x * moveSpeed * deltaTime;
            position.y += direction.y * moveSpeed * deltaTime;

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