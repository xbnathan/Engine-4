#pragma once

#include "Component.h"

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
    };
}
