#pragma once

namespace engine4 {
    class GameObject;

    class Component
    {
    protected:
        GameObject* gameObject = nullptr;

    public:
        virtual ~Component() = default;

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
        virtual void Render() {}
    };
}