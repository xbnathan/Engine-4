#pragma once

#include <vector>
#include <memory>
#include "Component.h"

namespace engine4 
{
    // represents an object in game world and manages its components and hierarchy
    class GameObject
    {
    private:
        // owns the components attached to this game object
        std::vector<std::unique_ptr<Component>> Components;

        // stores components waiting to be removed after update
        std::vector<Component*> PendingComponentRemove;

        bool started = false;
        bool updating = false;

        std::uint64_t ID = 0;
        std::string Name;

        // stores parent and child relationships between game objects
        GameObject* parent_ = nullptr;
        std::vector<GameObject*> children_;

        // checks whether a component is waiting for removal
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
            // remove components marked for removal during update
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
        GameObject(std::uint64_t id, std::string name) : ID(id), Name(std::move(name)) {};
        ~GameObject() = default;

        GameObject(const GameObject&) = delete;
        GameObject& operator=(const GameObject&) = delete;

        std::uint64_t GetID() const noexcept { return ID; }
        const std::string& GetName() const noexcept { return Name; }
        const std::vector<std::unique_ptr<Component>>& GetComponents() const noexcept { return Components; }

        GameObject* Parent() const noexcept { return parent_; }
        const std::vector<GameObject*>& Children() const noexcept { return children_; }

        template<class T>
        T* AddComponent()
        {
            // create and attach new component to this game object
            auto component = std::make_unique<T>(*this);
            T* ptr = component.get();

            ptr->SetGameObject(this);
            Components.push_back(std::move(component));

            // start component immediately if game object has already started
            if (started)
                ptr->Start();

            return ptr;
        }

        template<class T>
        T* GetComponent() const noexcept
        {
            // find first component matching requested type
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

            // defer removal while components are being updated to avoid invalidating iteration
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

            // start all attached components and child game objects
            for (const auto& component : Components)
            {
                if (!IsPendingRemoval(component.get()))
                    component->Start();
            }
            for (auto* child : children_) 
            {
                child->Start();
            }

            updating = false;
            HandleRemovals();
        }

        void Update(float deltaTime)
        {
            updating = true;

            // update components that aren't waiting for removal
            for (const auto& component : Components)
            {
                if (!IsPendingRemoval(component.get()))
                    component->Update(deltaTime);
            }

            updating = false;
            HandleRemovals();
        }

        void FixedUpdate(Engine& engine, float fixedDeltaTime)
        {
            updating = true;

            // run fixed updates on attached components
            for (const auto& component : Components)
            {
                if (!IsPendingRemoval(component.get()))
                    component->FixedUpdate(engine, fixedDeltaTime);
            }

            // propagate fixed updates to child game objects
            for (auto* child : children_) 
            {
                child->FixedUpdate(engine, fixedDeltaTime);
            }

            updating = false;
            HandleRemovals();
        }

        void Render(Engine& engine)
        {
            updating = true;

            // render attached components
            for (const auto& component : Components)
            {
                if (!IsPendingRemoval(component.get()))
                    component->Render(engine);
            }

            // render child game objects
            for (auto* child : children_) 
            {
                child->Render(engine);
            }

            updating = false;
            HandleRemovals();
        }

        void SetParent(GameObject* parent)
        {
            if (parent == parent_)
                return;

            //We need to make sure that one of the ancestors of this object is not the new parent, otherwise we would create a cyclical hierarchy.
            for (auto* ancestor = parent; ancestor != nullptr; ancestor = ancestor->parent_) 
            {
                if (ancestor == this)
                    return;
            }

            // remove this object from previous parent's children
            if (parent_) 
            {
                std::erase(parent_->children_, this);
            }

            parent_ = parent;

            // add this object to new parent's children
            if (parent_) 
            {
                parent_->children_.push_back(this);
            }
        }
    };
}
