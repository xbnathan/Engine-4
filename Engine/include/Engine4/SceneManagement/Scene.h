#pragma once

#include <Engine4/Physics/PhysicsSystem.h>

namespace engine4 
{
    class Engine;

    // manages game objects and their lifecycle within scenes
    class Scene final 
    {
    public:
        Scene(std::string name = "Untitled");
        Scene(Scene&&) = default;
        Scene& operator=(Scene&&) = default;
        Scene(const Scene&) = delete;
        Scene& operator=(const Scene&) = delete;

        // searches all game objects for requested component type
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
        bool DestroyObject(GameObject& object);
        bool IsPendingRemoval(GameObject& object) const;

        // removes queued objects and cleans up physics bodies
        void ProcessPendingObjectRemovals(PhysicsSystem& physicsSystem);

        const std::vector<std::unique_ptr<GameObject>>& Objects() const noexcept { return objects_; }

        // manage physics body creation and destruction for scene objects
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

        // stores objects waiting to be removed
        std::vector<GameObject*> PendingObjectRemove;
    };
}
