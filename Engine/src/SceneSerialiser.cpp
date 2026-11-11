#include "Engine4/SceneSerialiser.h"
#include <Engine4/Transform.h>
#include <Engine4/Sprite.h>
#include <Engine4/PhysicsComponent.h>
#include <nlohmann/json.hpp>
#include <fstream>
#include <stdexcept>

namespace engine4 {
    using json = nlohmann::json;

    engine4::Scene SceneSerialiser::FromJson(const std::string& text) {
        const auto data = json::parse(text);
        engine4::Scene scene(data.at("name").get<std::string>());

        for (const auto& item : data.at("objects")) {
            engine4::GameObject& object = scene.CreateObject(item.at("name").get<std::string>());

            for (const auto& entry : item.at("components")) {

                const std::string type = entry.at("type").get<std::string>();

                if (type == "Transform") {
                    Transform* transform = object.AddComponent<Transform>();
                    transform->Position = {entry.at("posX").get<float>(), entry.at("posY").get<float>()};
					transform->Scale = { entry.value("scaleX", 1.0f), entry.value("scaleY", 1.0f) };
                } 
                else if (type == "PhysicsComponent") {
                    PhysicsComponent* physics = object.AddComponent<PhysicsComponent>();
                    physics->density = entry.at("density").get<float>();
                    physics->friction = entry.at("friction").get<float>();
                }
                else if (type == "Sprite") {
                    Sprite* sprite = object.AddComponent<Sprite>();
                    sprite->texturePath = entry.at("texture").get<std::string>();
                    sprite->size = {entry.at("width").get<float>(), entry.at("height").get<float>()};
				}  
                else {
                    // Add new component types here.
                    throw std::runtime_error("Unknown component type: " + type);
                }
            }
        }
        scene.Start(); 
        return scene;
    }

    std::string SceneSerialiser::ToJson(const engine4::Scene& scene) {
        json data = {{"name", scene.Name()}, {"objects", json::array()}};
        for (const auto& object : scene.Objects()) {
            json item = {
                {"name", object->GetName()},
                {"components", json::array()}
            };
            for (const auto& component : object->GetComponents()) {
                if (const auto* transform = dynamic_cast<const Transform*>(component.get())) {
                    item["components"].push_back({{"type", "Transform"},
                        {"x", transform->Position.x}, {"y", transform->Position.y}});
                } 
                else if (const auto* physics = dynamic_cast<const PhysicsComponent*>(component.get())) {
                    item["components"].push_back({
                            {"type", "PhysicsComponent"},
                            {"density", physics->density},
                            {"friction", physics->friction}
                        });
                } 
                else {
                    throw std::runtime_error("Scene contains an unsupported component");
                }
            }
            data["objects"].push_back(std::move(item));
        }
		return data.dump(2); //The 2 here just specifies the indentation level the JSON output.
    }

    void SceneSerialiser::Save(const engine4::Scene& scene, const std::filesystem::path& path) {
        std::ofstream file(path);
        if (!file) 
            throw std::runtime_error("Cannot open scene for writing: " + path.string());
        file << ToJson(scene) << '\n';
        if (!file) 
            throw std::runtime_error("Cannot write scene: " + path.string());
    }
}
