#pragma once
#include <cmath>

#include "engine4/Component.h"
#include "engine4/GameObject.h"
#include "engine4/Transform.h"
#include "Engine4/Scene.h"

#include "engine4/PhysicsComponent.h"
#include <box2d/box2d.h>
#include <Log.h>

namespace engine4game {

    class PlayerController : public engine4::Component
    {
    private:
        engine4::PhysicsComponent* physics = nullptr;

        bool moveUp = false;
        bool moveDown = false;
        bool moveLeft = false;
        bool moveRight = false;

        float moveSpeed = 200.0f;

        bool jumpPressed = false;
        bool wasJumpPressed = false;

        float jumpForce = 200.0f;

    public:
        explicit PlayerController(engine4::GameObject& owner) : engine4::Component(owner) {}

        void Start() override
        {
            if (gameObject)
                physics = gameObject->GetComponent<engine4::PhysicsComponent>();
        }

        void FixedUpdate(float deltaTime) override
        {
            if (!physics || !b2Body_IsValid(physics->bodyId))
                return;

            engine4::Vector2 direction{ 0.0f, 0.0f };

            if (moveLeft)  direction.x -= 1.0f;
            if (moveRight) direction.x += 1.0f;
            if (moveDown)  direction.y += 1.0f;

            float length = std::sqrt(direction.x * direction.x + direction.y * direction.y);

            if (length > 0.0f)
            {
                direction.x /= length;
                direction.y /= length;
            }

            b2Vec2 velocity = b2Body_GetLinearVelocity(physics->bodyId);

            velocity.x = direction.x * moveSpeed;

            if (moveUp && !wasJumpPressed)
            {
                velocity.y = -jumpForce;
            }

            wasJumpPressed = moveUp;

            b2Body_SetLinearVelocity(physics->bodyId, velocity);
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

        std::string GetTypeName() const override
        {
            return "PlayerController";
        }

        float GetMoveSpeed()
        {
            return moveSpeed;
        }
    };

}