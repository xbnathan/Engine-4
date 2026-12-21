
#pragma once
#include <Engine4/Audio/AudioSystem.h>
#include <vector>
#include <algorithm>

namespace engine4game
{
    class PlayerController : public engine4::Component
    {
    private:
        engine4::PhysicsComponent* physics = nullptr;

        std::vector<engine4::PhysicsComponent*> groundContacts;

        bool moveUp = false;
        bool moveDown = false;
        bool moveLeft = false;
        bool moveRight = false;

        float moveSpeed = 200.0f;

        bool jumpPressed = false;
        bool wasJumpPressed = false;

        float jumpTolerance = 15.0f;
        float jumpForce = 200.0f;

    public:
        explicit PlayerController(engine4::GameObject& owner) : engine4::Component(owner) {}

        void Start() override
        {
            // retrieve physics component when object initialises
            if (gameObject)
                physics = gameObject->GetComponent<engine4::PhysicsComponent>();
        }

        void FixedUpdate(engine4::Engine& engine, float deltaTime) override
        {
            // retrieve physics component if not already available
            if (!physics)
                physics = Owner().GetComponent<engine4::PhysicsComponent>();

            // skip movement if physics body unavailable
            if (!physics || !b2Body_IsValid(physics->bodyId))
                return;

            // calculate movement direction from current input
            engine4::Vector2 direction{ 0.0f, 0.0f };

            if (moveLeft)  direction.x -= 1.0f;
            if (moveRight) direction.x += 1.0f;
            if (moveDown)  direction.y += 1.0f;

            // normalise direction to prevent diagonal being faster
            float length = std::sqrt(direction.x * direction.x + direction.y * direction.y);

            if (length > 0.0f)
            {
                direction.x /= length;
                direction.y /= length;
            }

            // retrieve current velocity before applying movement
            b2Vec2 velocity = b2Body_GetLinearVelocity(physics->bodyId);

            velocity.x = direction.x * moveSpeed;

            // jump only when grounded and the jump has been pressed
            if (moveUp && !wasJumpPressed && IsGrounded())
            {
                velocity.y = -jumpForce;
                groundContacts.clear();
                engine.Audio().PlaySound("audio/jump.wav", 0.4f);
            }

            wasJumpPressed = moveUp;

            b2Body_SetLinearVelocity(physics->bodyId, velocity);
        }

        // set movement input received from game
        void SetMovementInput(bool up, bool down, bool left, bool right)
        {
            moveUp = up;
            moveDown = down;
            moveLeft = left;
            moveRight = right;
        }

        // check whether player is grounded
        bool IsGrounded() const { return !groundContacts.empty(); }

        // add new ground contact
        void AddGroundContact(engine4::PhysicsComponent* contact)
        {
            if (contact && std::find(groundContacts.begin(), groundContacts.end(), contact) == groundContacts.end())
                groundContacts.push_back(contact);
        }

        // delete ground contact
        void RemoveGroundContact(engine4::PhysicsComponent* contact) { std::erase(groundContacts, contact); }

        void ClearGroundContacts() { groundContacts.clear(); }

        // only accept movement speeds that are >=0
        void SetMoveSpeed(float speed)
        {
            if (speed >= 0.0f)
                moveSpeed = speed;
        }

        std::string GetTypeName() const override { return "PlayerController"; }

        float GetMoveSpeed() { return moveSpeed; }

        float GetJumpTolerance() const { return jumpTolerance; }
    };

}
