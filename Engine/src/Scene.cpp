#include <Engine4/Scene.h>

namespace engine4 {

    Scene::Scene(std::string name) : name_(std::move(name)) {
    }

    GameObject& Scene::CreateObject(std::string name) {
        std::unique_ptr<GameObject> object = std::make_unique<GameObject>();
        GameObject& result = *object;
        objects_.push_back(std::move(object));
        return result;
    }
    void Scene::Start() {
        for (auto& object : objects_) {
            object->Start();
        }
    }
    void Scene::FixedUpdate(Engine& engine, float dt) {
        for (auto& object : objects_) {
            object->FixedUpdate(dt);
        }
    }
    void Scene::Render(Engine& engine) {
        for (auto& object : objects_) {
            object->Render();
        }
    }
}
