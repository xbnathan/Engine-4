#include "Engine4/SceneSerialiser.h"
#include <Engine4/Transform.h>
#include <Engine4/Sprite.h>
#include <Engine4/PhysicsComponent.h>
#include <nlohmann/json.hpp>
#include <fstream>
#include <stdexcept>
#include <unordered_map>
#include "Log.h"

namespace engine4 {
    using json = nlohmann::json;

    // Gets the map of component loader
    std::unordered_map<std::string, SceneSerialiser::ComponentLoader>& GetComponentLoader()
    {
        static std::unordered_map<std::string, SceneSerialiser::ComponentLoader> loader;

        return loader;
    }

	// Gets the map of component serialiser
    std::unordered_map<std::string, SceneSerialiser::ComponentSerialiser>& GetComponentSerialiser()
    {
        static std::unordered_map<std::string, SceneSerialiser::ComponentSerialiser> serialiser;

        return serialiser;
    }

    // Gets the type of Custom Component then adds it to the map of Custom Components
    void SceneSerialiser::RegisterComponent(const std::string& type, ComponentLoader loader, ComponentSerialiser serialiser)
    {
        GetComponentLoader()[type] = std::move(loader);
        GetComponentSerialiser()[type] = std::move(serialiser);
    }

    engine4::Scene SceneSerialiser::FromJson(const std::string& text) {
        const auto data = json::parse(text);
        engine4::Scene scene(data.at("name").get<std::string>());

        for (const auto& item : data.at("objects")) {
            const std::string objectName = item.at("name").get<std::string>();

            LOG_INFO("Creating object: {}", objectName);

            engine4::GameObject& object = scene.CreateObject(objectName);

            LOG_INFO("Objects currently in scene: {}", scene.Objects().size());

            for (const auto& entry : item.at("components")) {

                const std::string type = entry.at("type").get<std::string>();

                if (type == "Transform") {
                    Transform* transform = object.AddComponent<Transform>();
                    transform->Position = {entry.at("posX").get<float>(), entry.at("posY").get<float>()};
					transform->Scale = { entry.value("scaleX", 1.0f), entry.value("scaleY", 1.0f) };

                    LOG_ENGINE_INFO("Object is {}", object.GetName());
                    LOG_ENGINE_INFO("Its position x is {}", transform->Position.x);
                    LOG_ENGINE_INFO("Its position y is {}", transform->Position.y);
                } 
                else if (type == "PhysicsComponent") {
                    PhysicsComponent* physics = object.AddComponent<PhysicsComponent>();
                    physics->bodyType = entry.value("bodyType", std::string("dynamic")) == "static" ? b2_staticBody : b2_dynamicBody;
                    physics->density = entry.value("density", 1.0f);
                    physics->friction = entry.value("friction", 0.3f);
                    physics->restitution = entry.value("restitution", 0.0f);
                    physics->fixedRotation = entry.value("fixedRotation", false);
                    physics->isSensor = entry.value("isSensor", false);
                }
                else if (type == "Sprite") {
                    Sprite* sprite = object.AddComponent<Sprite>();
                    sprite->texturePath = entry.at("texture").get<std::string>();
                    sprite->size = {entry.at("width").get<float>(), entry.at("height").get<float>()};
                    sprite->layer = entry.value("layer", 0);
				}  
                else
                {
                    // Grabs the Custom Component Loader, Attempts to find the Custom Component if any exist, And adds them if they do exist
                    auto& customComponent = GetComponentLoader();

                    auto it = customComponent.find(type);

                    if (it == customComponent.end())
                    {
                        throw std::runtime_error("Unknown component type : " + type);
                    }

                    it->second(object, entry);
                }
            }
        }
        // Parents are linked after all objects exist, so their order in JSON does not matter.
        const auto& objects = data.at("objects");
        for (std::size_t i = 0; i < objects.size(); ++i) {
            if (objects[i].contains("parent")) {
                const auto parentIndex = objects[i].at("parent").get<std::size_t>();
                scene.Objects()[i]->SetParent(scene.Objects().at(parentIndex).get());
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
            if (object->Parent()) {
                for (std::size_t i = 0; i < scene.Objects().size(); ++i) {
                    if (scene.Objects()[i].get() == object->Parent()) {
                        item["parent"] = i;
                        break;
                    }
                }
            }

            //LOG_ENGINE_INFO("Preparing to save {}", object->GetName());

            for (const auto& component : object->GetComponents()) {
                if (const auto* transform = dynamic_cast<const Transform*>(component.get()))
                {
                    item["components"].push_back({
                        {"type", "Transform"},
                        {"posX", transform->Position.x}, {"posY", transform->Position.y},
                        {"scaleX", transform->Scale.x}, {"scaleY", transform->Scale.y}
                    });

                    //LOG_ENGINE_INFO("Object is {}", object->GetName());
                    //LOG_ENGINE_INFO("Its position x is {}", transform->Position.x);
                    //LOG_ENGINE_INFO("Its position y is {}", transform->Position.y);
                }
                else if (const auto* physics = dynamic_cast<const PhysicsComponent*>(component.get()))
                {
                    item["components"].push_back({
                        {"type", "PhysicsComponent"},
                        {"bodyType", physics->bodyType == b2_staticBody ? "static" : "dynamic"},
                        {"density", physics->density},
                        {"friction", physics->friction},
                        {"restitution", physics->restitution},
                        {"fixedRotation", physics->fixedRotation},
                        {"isSensor", physics->isSensor }
                    });
                }
                else if (const auto* sprite = dynamic_cast<const Sprite*>(component.get()))
                {
                    item["components"].push_back({
                        {"type", "Sprite"},
                        {"texture", sprite->texturePath},
                        {"width", sprite->size.x}, {"height", sprite->size.y},
                        {"layer", sprite->layer}
                    });
                }
                else
                {
                    const std::string type = component->GetTypeName();

                    auto& customComponent = GetComponentSerialiser();

                    auto it = customComponent.find(type);

                    if (it == customComponent.end())
                    {
                        throw std::runtime_error("Unknown component type : " + type);
                    }

                    json componentData = it->second(*object);
                    componentData["type"] = type;

                    item["components"].push_back(componentData);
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
