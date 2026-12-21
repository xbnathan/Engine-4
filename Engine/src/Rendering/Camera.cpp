#include "Engine4/Rendering/Camera.h"

namespace engine4
{

    void Camera::SetPosition(const engine4::Vector2& position)
    {
        position_ = position;
    }

    void Camera::Move(const engine4::Vector2& offset)
    {
        position_ += offset;
    }

    void Camera::SetZoom(float zoom)
    {
        // only accept positive zoom values
        if (zoom > 0.0f)
            zoom_ = zoom;
    }

    void Camera::CameraFollow(const Transform& target)
    {
        // start with target's position
        position_ = target.GetPosition();

        // offset camera to centre of target
        position_.x += target.GetScale().x * 0.5f;
        position_.y += target.GetScale().y * 0.5f;
    }

    const engine4::Vector2& Camera::GetPosition() const
    {
        return position_;
    }

    float Camera::GetZoom() const
    {
        return zoom_;
    }

}
