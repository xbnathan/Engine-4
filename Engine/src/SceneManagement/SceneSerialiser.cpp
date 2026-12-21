#include "Engine4/SceneManagement/SceneSerialiser.h"
#include <Engine4/Rendering/SpriteComponent.h>
#include <fstream>

namespace engine4 
{
    using json = nlohmann::json;

    // stores JSON loading and saving functions associated with custom component type
    struct ComponentRegistration 
    {
        SceneSerialiser::ComponentLoader loader;
        SceneSerialiser::ComponentSerialiser serialiser;
    };

    // provides access to registry of custom component types
    std::unordered_map<std::string, ComponentRegistration>& GetComponentRegistry()
    {
        static std::unordered_map<std::string, ComponentRegistration> registry;

        return registry;
    }

    void SceneSerialiser::RegisterComponent(const std::string& type, ComponentLoader loader, ComponentSerialiser serialiser)
    {
        // register or replace functions associated with this component
        GetComponentRegistry()[type] = { std::move(loader), std::move(serialiser) };
    }

    engine4::Scene SceneSerialiser::FromJson(const std::string& text) 
    {
        const auto data = json::parse(text);
        engine4::Scene scene(data.at("name").get<std::string>());

        // recreate each game object and components from saved scene data
        for (const auto& item : data.at("objects")) 
        {
            const std::string objectName = item.at("name").get<std::string>();

            engine4::GameObject& object = scene.CreateObject(objectName);

            for (const auto& entry : item.at("components")) 
            {
                const std::string type = entry.at("type").get<std::string>();

                // load built in components using their JSON properties
                if (type == "Transform") 
                {
                    Transform* transform = object.AddComponent<Transform>();
                    transform->Position = { entry.at("posX").get<float>(), entry.at("posY").get<float>() };
                    transform->Scale = { entry.value("scaleX", 1.0f), entry.value("scaleY", 1.0f) };
                    transform->Rotation = entry.value("rotation", 0.0f);
                }
                else if (type == "PhysicsComponent") 
                {
                    PhysicsComponent* physics = object.AddComponent<PhysicsComponent>();
                    physics->bodyType = entry.value("bodyType", std::string("dynamic")) == "static" ? b2_staticBody : b2_dynamicBody;
                    physics->density = entry.value("density", 1.0f);
                    physics->friction = entry.value("friction", 0.3f);
                    physics->restitution = entry.value("restitution", 0.0f);
                    physics->fixedRotation = entry.value("fixedRotation", false);
                    physics->isSensor = entry.value("isSensor", false);
                }
                else if (type == "Sprite") 
                {
                    SpriteComponent* sprite = object.AddComponent<SpriteComponent>();
                    sprite->texturePath = entry.at("texture").get<std::string>();
                    sprite->size = { entry.at("width").get<float>(), entry.at("height").get<float>() };
                    sprite->layer = entry.value("layer", 0);
                }
                else
                {
                    // look up registered loader for components not handled by built in types
                    auto& customComponent = GetComponentRegistry();

                    auto it = customComponent.find(type);

                    if (it == customComponent.end())
                    {
                        throw std::runtime_error("Unknown component type : " + type);
                    }

                    it->second.loader(object, entry);
                }
            }
        }

        // link parent relationships after creating all objects so JSON ordering doesn't matter
        const auto& objects = data.at("objects");
        for (std::size_t i = 0; i < objects.size(); ++i) 
        {
            if (objects[i].contains("parent")) 
            {
                const auto parentIndex = objects[i].at("parent").get<std::size_t>();
                scene.Objects()[i]->SetParent(scene.Objects().at(parentIndex).get());
            }
        }

        scene.Start();
        return scene;
    }

    std::string SceneSerialiser::ToJson(const engine4::Scene& scene) 
    {
        json data = { {"name", scene.Name()}, {"objects", json::array()} };

        // serialise each game object including hierarchy and components
        for (const auto& object : scene.Objects()) 
        {
            json item = 
            {
                {"name", object->GetName()},
                {"components", json::array()}
            };

            // store parent's index so hierarchy can be reconstructed when loading
            if (object->Parent()) 
            {
                for (std::size_t i = 0; i < scene.Objects().size(); ++i) 
                {
                    if (scene.Objects()[i].get() == object->Parent()) 
                    {
                        item["parent"] = i;
                        break;
                    }
                }
            }

            for (const auto& component : object->GetComponents()) 
            {
                if (const auto* transform = dynamic_cast<const Transform*>(component.get()))
                {
                    item["components"].push_back
                    ({
                        {"type", "Transform"},
                        {"posX", transform->Position.x}, {"posY", transform->Position.y},
                        {"scaleX", transform->Scale.x}, {"scaleY", transform->Scale.y},
                        {"rotation", transform->Rotation}
                    });
                }
                else if (const auto* physics = dynamic_cast<const PhysicsComponent*>(component.get()))
                {
                    item["components"].push_back
                    ({
                        {"type", "PhysicsComponent"},
                        {"bodyType", physics->bodyType == b2_staticBody ? "static" : "dynamic"},
                        {"density", physics->density},
                        {"friction", physics->friction},
                        {"restitution", physics->restitution},
                        {"fixedRotation", physics->fixedRotation},
                        {"isSensor", physics->isSensor }
                    });
                }
                else if (const auto* sprite = dynamic_cast<const SpriteComponent*>(component.get()))
                {
                    item["components"].push_back
                    ({
                        {"type", "Sprite"},
                        {"texture", sprite->texturePath},
                        {"width", sprite->size.x}, {"height", sprite->size.y},
                        {"layer", sprite->layer}
                    });
                }
                else
                {
                    // use registered serialiser for custom components
                    const std::string type = component->GetTypeName();

                    auto& customComponent = GetComponentRegistry();

                    auto it = customComponent.find(type);

                    if (it == customComponent.end())
                    {
                        throw std::runtime_error("Unknown component type : " + type);
                    }

                    json componentData = it->second.serialiser(*object);
                    componentData["type"] = type;

                    item["components"].push_back(componentData);
                }
            }

            data["objects"].push_back(std::move(item));
        }

        return data.dump(2); // The 2 specifies the indentation level of the JSON output.
    }

    void SceneSerialiser::Save(const engine4::Scene& scene, const std::filesystem::path& path) 
    {
        std::ofstream file(path);

        if (!file)
            throw std::runtime_error("Cannot open scene for writing: " + path.string());

        file << ToJson(scene) << '\n';

        if (!file)
            throw std::runtime_error("Cannot write scene: " + path.string());
    }
}
