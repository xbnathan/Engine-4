#pragma once

#include <string>

namespace engine4 {

    class GameObject;
    class Engine;

    class Component
    {
    protected:
        GameObject* gameObject = nullptr;

    public:
        virtual ~Component() = default;

        virtual std::string GetTypeName() const = 0;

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