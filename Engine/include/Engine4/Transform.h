#pragma once

#include "Component.h"
#include <Engine4/GameObject.h>
#include <cmath>

namespace engine4 {

    struct Vector2
    {
        float x = 0.0f;
        float y = 0.0f;

        Vector2() = default;

        Vector2(float x, float y)
            : x(x), y(y)
        {
        }

        Vector2 operator+(const Vector2& other) const
        {
            return {
                x + other.x,
                y + other.y
            };
        }

        Vector2& operator+=(const Vector2& other)
        {
            x += other.x;
            y += other.y;
            return *this;
        }
    };

    constexpr float deg2rad = 3.14159265358979323846f / 180.0f;

    class Transform : public Component
    {
    private:

    public:
        Vector2 Position{ 0.0f, 0.0f };
        Vector2 Scale{ 1.0f, 1.0f };
        float Rotation = 0.0f;

		using Component::Component;
        Transform() = default;
        ~Transform() override = default;

        std::string GetTypeName() const override
        {
            return "Transform";
        }

        const Vector2& GetPosition() const noexcept
        {
            return Position;
        }

        void SetPosition(const Vector2& position) noexcept
        {
            Position = position;
        }

        void SetPosition(float x, float y) noexcept
        {
            Position = Vector2{ x, y };
        }

        const Vector2& GetScale() const noexcept
        {
            return Scale;
        }

        void SetScale(const Vector2& scale) noexcept
        {
            Scale = scale;
        }

        void SetScale(float x, float y) noexcept
        {
            Scale = Vector2{ x, y };
        }

        float GetRotation() const noexcept
        {
            return Rotation;
        }

        void SetRotation(float rotation) noexcept
        {
            Rotation = rotation;
        }


        struct WorldTransform {
            engine4::Vector2 position;
            float rotation;
            engine4::Vector2 scale;
        };

        // We get the World transform backwards by traversing up the hierarchy.
        // It would be better to pass down the world transform state as we traverse the hierarchy rather than completely reconstruct it every time.
        // But since Transform is on the Game side, the Engine side doesn't know about it.
        WorldTransform World() const {
            const Transform* parentTransform = nullptr;

            //Traverse up the hierarchy to find the first parent with a Transform component.
            //This could all be avoided if Transform was baked into the GameObject definition or was a required component.
            for (engine4::GameObject* parent = Owner().Parent(); parent != nullptr && parentTransform == nullptr; parent = parent->Parent()) {
                parentTransform = parent->GetComponent<Transform>();
            }
            //If there is no parent with a Transform component, return the local transform as the world transform.
            if (!parentTransform)
                return { Position, Rotation, Scale };

            const auto worldParent = parentTransform->World();
            const float angle = worldParent.rotation * deg2rad;
            const float x = Position.x * worldParent.scale.x;
            const float y = Position.y * worldParent.scale.y;
            return WorldTransform{
                Vector2{worldParent.position.x + x * std::cos(angle) - y * std::sin(angle), worldParent.position.y + x * std::sin(angle) + y * std::cos(angle)},
                worldParent.rotation + Rotation,
                Vector2{worldParent.scale.x * Scale.x, worldParent.scale.y * Scale.y}
            };
        }

        WorldTransform Combine(const WorldTransform& worldParent) const {
            const float angle = worldParent.rotation * deg2rad;
            const float x = Position.x * worldParent.scale.x;
            const float y = Position.y * worldParent.scale.y;
            return WorldTransform{
                Vector2{worldParent.position.x + x * std::cos(angle) - y * std::sin(angle), worldParent.position.y + x * std::sin(angle) + y * std::cos(angle)},
                worldParent.rotation + Rotation,
                Vector2{worldParent.scale.x * Scale.x, worldParent.scale.y * Scale.y}
            };
        }
    };
}
