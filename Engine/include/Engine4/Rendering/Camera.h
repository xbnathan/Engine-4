#pragma once

#include "../Transform.h"

namespace engine4
{
    // controls camera position and zoom
    class Camera
    {
    private:
        engine4::Vector2 position_{ 0.0f, 0.0f };
        float zoom_ = 1.0f;

    public:
        Camera() = default;

        void SetPosition(const engine4::Vector2& position);
        void Move(const engine4::Vector2& offset);

        void SetZoom(float zoom);

        // positions camera at centre of target
        void CameraFollow(const Transform& target);

        const engine4::Vector2& GetPosition() const;
        float GetZoom() const;
    };

}