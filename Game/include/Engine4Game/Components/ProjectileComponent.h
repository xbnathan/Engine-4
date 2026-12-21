#pragma once

namespace engine4game 
{
    class ProjectileComponent : public engine4::Component
    {
    private:
        engine4::Vector2 startPosition;
        engine4::GameObject* objectThatFired = nullptr;
        float maxDistance = 100.0f;

    public:
        explicit ProjectileComponent(engine4::GameObject& owner) : engine4::Component(owner) {}

        std::string GetTypeName() const override { return "ProjectileComponent"; }

        engine4::Vector2 GetStartPosition() const { return startPosition; }

        float GetMaxDistance() const { return maxDistance; }

        // set maxi distance projectile can travel
        void SetMaxDistance(float maxDistanceVal) { maxDistance = maxDistanceVal; }

        // store starting position who is firing and max distance
        void Initialise(engine4::Vector2 position, engine4::GameObject* owner, float distance)
        {
            startPosition = position;
            objectThatFired = owner;
            maxDistance = distance;
        }

        // check whether object is the one that fired
        bool IsObjectThatFired(engine4::GameObject& object) const
        {
            return objectThatFired == &object;
        }

        // check whether projectile has travelled beyond max distance
        bool OverMaxDistance(engine4::Vector2 position) const
        {
            float x = position.x - startPosition.x;
            float y = position.y - startPosition.y;
            return (x * x + y * y) >= maxDistance * maxDistance;
        }
    };

}