#include <Engine4/SceneManagement/Scene.h>
#include <Engine4/Rendering/SpriteComponent.h>

namespace engine4
{
    Scene::Scene(std::string name) : name_(std::move(name)) {}

    GameObject& Scene::CreateObject(std::string name)
    {
        // create game object with next available scene ID
        std::unique_ptr<GameObject> object = std::make_unique<GameObject>(nextId_++, std::move(name));

        GameObject& result = *object;
        objects_.push_back(std::move(object));

        return result;
    }

    bool Scene::DestroyObject(GameObject& object)
    {
        // check whether object belongs to scene
        for (auto& existing : objects_)
        {
            if (existing.get() == &object)
            {
                // queue object for removal if it's not already pending
                if (std::find(PendingObjectRemove.begin(), PendingObjectRemove.end(), &object) == PendingObjectRemove.end())
                    PendingObjectRemove.push_back(&object);

                return true;
            }
        }

        return false;
    }

    bool Scene::IsPendingRemoval(GameObject& object) const
    {
        // check whether object is waiting for removal
        return std::find(PendingObjectRemove.begin(), PendingObjectRemove.end(), &object) != PendingObjectRemove.end();
    }

    void Scene::ProcessPendingObjectRemovals(PhysicsSystem& physicsSystem)
    {
        for (GameObject* object : PendingObjectRemove)
        {
            // detach all children before removing their parent
            while (!object->Children().empty())
                object->Children().back()->SetParent(nullptr);

            // detach object from its own parent
            object->SetParent(nullptr);

            // destroy object's physics body before removing its component
            auto* physics = object->GetComponent<PhysicsComponent>();

            if (physics)
                physicsSystem.DestroyBody(*physics);

            // remove object from scene
            std::erase_if(objects_, [object](const std::unique_ptr<GameObject>& existing) { return existing.get() == object; });
        }

        // clear removal queue after processing all objects
        PendingObjectRemove.clear();
    }

    void Scene::InitialisePhysics(PhysicsSystem& physicsSystem)
    {
        for (auto& object : objects_)
        {
            // retrieve components required to create physics body
            auto* transform = object->GetComponent<Transform>();
            auto* sprite = object->GetComponent<SpriteComponent>();
            auto* physics = object->GetComponent<PhysicsComponent>();

            // skip objects that don't have all of these
            if (!transform || !sprite || !physics)
                continue;

            // use world position and scale when creating physics body
            auto world = transform->World();

            physicsSystem.CreateBoxBody(*physics, b2Vec2(world.position.x, world.position.y), b2Vec2(sprite->size.x * world.scale.x, sprite->size.y * world.scale.y));
        }
    }

    void Scene::UpdatePhysics(PhysicsSystem& physicsSystem, float dt)
    {
        // advance physics simulation
        physicsSystem.Update(dt);

        for (auto& object : objects_)
        {
            // retrieve components needed to synchronise object
            auto* transform = object->GetComponent<Transform>();
            auto* sprite = object->GetComponent<SpriteComponent>();
            auto* physics = object->GetComponent<PhysicsComponent>();

            if (!transform || !sprite || !physics)
                continue;

            // update transform using physics body's position
            auto world = transform->World();

            physicsSystem.SynchroniseTransform(*physics, *transform, b2Vec2(sprite->size.x * world.scale.x, sprite->size.y * world.scale.y));
        }
    }

    void Scene::ShutdownPhysics(PhysicsSystem& physicsSystem)
    {
        for (auto& object : objects_)
        {
            // retrieve and destroy any physics body attached to object
            auto* physics = object->GetComponent<PhysicsComponent>();

            if (physics)
                physicsSystem.DestroyBody(*physics);
        }
    }

    void Scene::Start()
    {
        // start only root objects to avoid starting children more than once
        for (auto& object : objects_)
        {
            if (!object->Parent())
                object->Start();
        }
    }

    void Scene::FixedUpdate(Engine& engine, float dt)
    {
        // update only root objects, allowing them to update their children
        for (auto& object : objects_)
        {
            if (!object->Parent())
                object->FixedUpdate(engine, dt);
        }
    }

    void Scene::Render(Engine& engine) {
        // render only root objects, allowing them to render their children
        for (auto& object : objects_)
        {
            if (!object->Parent())
                object->Render(engine);
        }
    }
}
