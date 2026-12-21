#pragma once

#include <cmath>

namespace engine4
{
    struct Vector2
    {
        float x = 0.0f;
        float y = 0.0f;

        Vector2() = default;

        Vector2(float x, float y) : x(x), y(y) {}

        // addition
        Vector2 operator+(const Vector2& other) const
        {
            return { x + other.x, y + other.y };
        }

        Vector2& operator+=(const Vector2& other)
        {
            x += other.x;
            y += other.y;
            return *this;
        }

        // subtraction
        Vector2 operator-(const Vector2& other) const
        {
            return { x - other.x, y - other.y };
        }

        Vector2& operator-=(const Vector2& other)
        {
            x -= other.x;
            y -= other.y;
            return *this;
        }

        // multiplication
        Vector2 operator*(float scalar) const
        {
            return { x * scalar, y * scalar };
        }

        Vector2& operator*=(float scalar)
        {
            x *= scalar;
            y *= scalar;
            return *this;
        }

        // division
        Vector2 operator/(float scalar) const
        {
            return scalar != 0.0f ? Vector2{ x / scalar, y / scalar } : Vector2();
        }

        Vector2& operator/=(float scalar)
        {
            if (scalar != 0.0f) { x /= scalar; y /= scalar; }
            return *this;
        }

        // equality
        bool operator==(const Vector2& other) const
        {
            return x == other.x && y == other.y;
        }

        bool operator!=(const Vector2& other) const
        {
            return !(*this == other);
        }

        // magnitude
        float Magnitude() const
        {
            return std::sqrt(x * x + y * y);
        }

        float SqrMagnitude() const
        {
            return x * x + y * y;
        }

        float MagnitudeSquared() const
        {
            return SqrMagnitude();
        }

        // normalization
        Vector2 Normalized() const
        {
            float magnitude = Magnitude();
            return magnitude > 0.0f ? *this / magnitude : Vector2();
        }

        void Normalize()
        {
            float magnitude = Magnitude();
            if (magnitude > 0.0f) *this /= magnitude;
        }

        // dot product
        float Dot(const Vector2& other) const
        {
            return x * other.x + y * other.y;
        }

        // distance
        float Distance(const Vector2& other) const
        {
            return (*this - other).Magnitude();
        }

        float SqrDistance(const Vector2& other) const
        {
            return (*this - other).SqrMagnitude();
        }

        // perpendicular
        Vector2 Perpendicular() const
        {
            return { -y, x };
        }

        // interpolation
        static Vector2 Lerp(const Vector2& a, const Vector2& b, float t)
        {
            return a + (b - a) * t;
        }

        // direction
        Vector2 DirectionTo(const Vector2& other) const
        {
            return (other - *this).Normalized();
        }
    };

    // allows scalar * Vector2
    inline Vector2 operator*(float scalar, const Vector2& vector)
    {
        return vector * scalar;
    }
}
