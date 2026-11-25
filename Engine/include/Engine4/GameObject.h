#pragma once

#include <vector>
#include <memory>
#include <string>
#include <cstdint>
#include <utility>
#include "Component.h"

namespace engine4 {

    class GameObject
    {
    private:
        std::vector<std::unique_ptr<Component>> Components;
        std::vector<Component*> PendingComponentRemove;
        bool started = false;
        bool updating = false;
        std::uint64_t Id;
        std::string Name;
        GameObject* parent_ = nullptr;
        std::vector<GameObject*> children_;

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
        GameObject(std::uint64_t id, std::string name) : Id(id), Name(std::move(name)) {};
        ~GameObject() = default;

        GameObject(const GameObject&) = delete;
        GameObject& operator=(const GameObject&) = delete;

        std::uint64_t GetId() const noexcept { return Id; }
        const std::string& GetName() const noexcept { return Name; }
        const std::vector<std::unique_ptr<Component>>& GetComponents() const noexcept { return Components; }
        GameObject* Parent() const noexcept { return parent_; }
        const std::vector<GameObject*>& Children() const noexcept { return children_; }

        template<class T>
        T* AddComponent()
        {
            auto component = std::make_unique<T>(*this);
            T* ptr = component.get();

            ptr->SetGameObject(this);
            Components.push_back(std::move(component));

            if (started)
                ptr->Start();

            return ptr;
        }

        template<class T>
        T* GetComponent() const noexcept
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
            for (auto* child : children_) {
                child->Start();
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
            for (auto* child : children_) {
                child->FixedUpdate(fixedDeltaTime);
            }
            updating = false;
            HandleRemovals();
        }

        void Render(Engine& engine)
        {
            updating = true;

            for (const auto& component : Components)
            {
                if (!IsPendingRemoval(component.get()))
                    component->Render(engine);
            }
            for (auto* child : children_) {
                child->Render(engine);
            }
            updating = false;
            HandleRemovals();
        }

        void SetParent(GameObject* parent)
        {
            if (parent == parent_)
                return;

            //We need to make sure that one of the ancestors of this object is not the new parent, otherwise we would create a cyclical hierarcy.
            for (auto* ancestor = parent; ancestor != nullptr; ancestor = ancestor->parent_) {
                if (ancestor == this)
                    return;
            }
            if (parent_) {
                std::erase(parent_->children_, this);
            }
            parent_ = parent;
            if (parent_) {
                parent_->children_.push_back(this);
            }
        }
    };

}