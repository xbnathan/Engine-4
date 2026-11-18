#pragma once

#include <string>

namespace engine4 {

    class GameObject;
    class Engine;

    class Component
    {
    protected:
        GameObject* gameObject = nullptr;
        GameObject& owner_;

    public:
        explicit Component(GameObject& owner) noexcept : owner_(owner) {}
        virtual ~Component() = default;
        Component(const Component&) = delete;
        Component& operator=(const Component&) = delete;

        virtual std::string GetTypeName() const = 0;

        GameObject& Owner() const noexcept { return owner_; }

        void SetGameObject(GameObject* gameObject) noexcept
        {
            this->gameObject = gameObject;
        }

        GameObject* GetGameObject() const noexcept
        {
            return gameObject;
        }

        virtual void Start() {}
        virtual void Update(float deltaTime) {}
        virtual void FixedUpdate(float fixedDeltaTime) {}
        virtual void Render(Engine& engine) {}
    };
}