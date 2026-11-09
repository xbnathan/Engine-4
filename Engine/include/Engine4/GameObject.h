#pragma once

#include <vector>
#include <memory>

#include "Component.h"

namespace engine4 {

    class GameObject
    {
    private:
        std::vector<std::unique_ptr<Component>> Components;
        std::vector<Component*> PendingComponentRemove;
        bool started = false;
        bool updating = false;

        bool IsPendingRemoval(Component* component) const
        {
            for (Component* pending : PendingComponentRemove)
            {
                if (pending == component)
                    return true;
            }

            return false;
        }

        void HandleRemovals()
        {
            for (Component* component : PendingComponentRemove)
            {
                for (auto i = Components.begin(); i != Components.end(); ++i)
                {
                    if (i->get() == component)
                    {
                        Components.erase(i);
                        break;
                    }
                }
            }

            PendingComponentRemove.clear();
        }

    public:
        GameObject() = default;
        ~GameObject() = default;

        GameObject(const GameObject&) = delete;
        GameObject& operator=(const GameObject&) = delete;

        template<class T>
        T* AddComponent()
        {
            auto component = std::make_unique<T>();
            T* ptr = component.get();

            ptr->SetGameObject(this);
            Components.push_back(std::move(component));

            if (started)
                ptr->Start();

            return ptr;
        }

        template<class T>
        T* GetComponent() noexcept
        {
            for (const auto& component : Components)
            {
                T* getComponent = dynamic_cast<T*>(component.get());

                if (getComponent && !IsPendingRemoval(getComponent))
                    return getComponent;
            }

            return nullptr;
        }

        template<class T>
        bool RemoveComponent() noexcept
        {
            T* component = GetComponent<T>();

            if (!component)
                return false;

            if (updating)
            {
                if (!IsPendingRemoval(component))
                    PendingComponentRemove.push_back(component);
            }
            else
            {
                for (auto i = Components.begin(); i != Components.end(); ++i)
                {
                    if (i->get() == component)
                    {
                        Components.erase(i);
                        break;
                    }
                }
            }

            return true;
        }

        void Start()
        {
            if (started)
                return;

            started = true;
            updating = true;

            for (const auto& component : Components)
            {
                if (!IsPendingRemoval(component.get()))
                    component->Start();
            }

            updating = false;
            HandleRemovals();
        }

        void Update(float deltaTime)
        {
            updating = true;

            for (const auto& component : Components)
            {
                if (!IsPendingRemoval(component.get()))
                    component->Update(deltaTime);
            }

            updating = false;
            HandleRemovals();
        }

        void FixedUpdate(float fixedDeltaTime)
        {
            updating = true;

            for (const auto& component : Components)
            {
                if (!IsPendingRemoval(component.get()))
                    component->FixedUpdate(fixedDeltaTime);
            }

            updating = false;
            HandleRemovals();
        }

        void Render()
        {
            updating = true;

            for (const auto& component : Components)
            {
                if (!IsPendingRemoval(component.get()))
                    component->Render();
            }

            updating = false;
            HandleRemovals();
        }
    };

}