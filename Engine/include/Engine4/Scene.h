#pragma once
#include <engine4/GameObject.h>
#include <engine4/PhysicsSystem.h>
#include <memory>
#include <string>
#include <vector>

namespace engine4 {
    class Engine;

    class Scene final {
    public:
        Scene(std::string name = "Untitled");
        Scene(Scene&&) = default;
        Scene& operator=(Scene&&) = default;
        Scene(const Scene&) = delete;
        Scene& operator=(const Scene&) = delete;

        template<class T>
        T* GetComponent() const noexcept
        {
            for (const auto& object : objects_)
            {
                if (T* component = object->GetComponent<T>())
                    return component;
            }

            return nullptr;
        }

        const std::string& Name() const noexcept { return name_; }
        GameObject& CreateObject(std::string name);
        const std::vector<std::unique_ptr<GameObject>>& Objects() const noexcept { return objects_; }

        void InitialisePhysics(PhysicsSystem& physicsSystem);
        void UpdatePhysics(PhysicsSystem& physicsSystem, float dt);
        void ShutdownPhysics(PhysicsSystem& physicsSystem);

        void Start();
        void FixedUpdate(Engine& engine, float dt);
        void Render(Engine& engine);

    private:
        std::string name_;
        std::uint64_t nextId_ = 1; // IDs are unique within this scene, including after loading.
        std::vector<std::unique_ptr<GameObject>> objects_;
    };
}
