#pragma once

#include <string>

namespace engine4 
{
    class GameObject;
    class Engine;

    // base class for components attached to game objects
    class Component
    {
    protected:
        GameObject* gameObject = nullptr;
        GameObject& owner_;

    public:
        explicit Component(GameObject& owner) noexcept : owner_(owner) {}
        virtual ~Component() = default;

        // prevent copying components
        Component(const Component&) = delete;
        Component& operator=(const Component&) = delete;

        virtual std::string GetTypeName() const = 0;

        // returns game object that owns this component
        GameObject& Owner() const noexcept { return owner_; }

        void SetGameObject(GameObject* gameObject) noexcept
        {
            this->gameObject = gameObject;
        }

        GameObject* GetGameObject() const noexcept
        {
            return gameObject;
        }

        // component lifecycle functions
        virtual void Start() {}
        virtual void Update(float deltaTime) {}
        virtual void FixedUpdate(Engine& engine, float fixedDeltaTime) {}
        virtual void Render(Engine& engine) {}
    };
}
