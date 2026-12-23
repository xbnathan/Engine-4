#include "Engine4/Rendering/Camera.h"
#include <Engine4/Rendering/SpriteComponent.h>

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
        // start with target's world position
        position_ = target.World().position;

        // get targets's sprite
        auto* sprite = target.Owner().GetComponent<SpriteComponent>();

        if (sprite)
        {
            // offset camera to centre of target
            position_.x += sprite->GetSize().x * target.World().scale.x * 0.5f;
            position_.y += sprite->GetSize().y * target.World().scale.y * 0.5f;
        }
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
