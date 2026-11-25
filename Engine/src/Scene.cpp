#include <Engine4/Scene.h>
#include <Engine4/PhysicsSystem.h>
#include <Engine4/Transform.h>
#include <Engine4/PhysicsComponent.h>
#include <Engine4/Sprite.h>
#include <box2d/box2d.h>

namespace engine4 {

    Scene::Scene(std::string name) : name_(std::move(name)) {
    }

    GameObject& Scene::CreateObject(std::string name) {
        std::unique_ptr<GameObject> object = std::make_unique<GameObject>(nextId_++, std::move(name));
        GameObject& result = *object;
        objects_.push_back(std::move(object));
        return result;
    }

    void Scene::InitialisePhysics(PhysicsSystem& physicsSystem)
    {
        for (auto& object : objects_)
        {
            auto* transform = object->GetComponent<Transform>();
            auto* sprite = object->GetComponent<Sprite>();
            auto* physics = object->GetComponent<PhysicsComponent>();

            if (!transform || !physics)
                continue;

            physicsSystem.CreateBoxBody(
                *physics,
                b2Vec2(transform->GetPosition().x, transform->GetPosition().y),
                b2Vec2(sprite->size.x, sprite->size.y)
            );
        }
    }

    void Scene::UpdatePhysics(PhysicsSystem& physicsSystem, float dt)
    {
        physicsSystem.Update(dt);

        for (auto& object : objects_)
        {
            auto* transform = object->GetComponent<Transform>();
            auto* sprite = object->GetComponent<Sprite>();
            auto* physics = object->GetComponent<PhysicsComponent>();

            if (!transform || !physics)
                continue;

            physicsSystem.SynchroniseTransform(
                *physics,
                *transform,
                b2Vec2(sprite->size.x, sprite->size.y)
            );
        }
    }

    void Scene::ShutdownPhysics(PhysicsSystem& physicsSystem)
    {
        for (auto& object : objects_)
        {
            auto* physics = object->GetComponent<PhysicsComponent>();

            if (physics)
                physicsSystem.DestroyBody(*physics);
        }
    }

    void Scene::Start() {
        for (auto& object : objects_) {
            if (!object->Parent()) {
                object->Start();
            }
        }
    }
    void Scene::FixedUpdate(Engine& engine, float dt) {
        for (auto& object : objects_) {
            if (!object->Parent()) {
                object->FixedUpdate(dt);
            }
        }
    }
    void Scene::Render(Engine& engine) {
        for (auto& object : objects_) {
            if (!object->Parent()) {
                object->Render(engine);
            }
        }
    }
}
