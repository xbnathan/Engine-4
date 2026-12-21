#pragma once

#include <Engine4/SceneManagement/Scene.h>
#include <nlohmann/json.hpp>

namespace engine4 
{
    class SceneSerialiser final 
    {
    public:
        // function types used to load and save custom components through JSON
        using ComponentLoader = std::function<void(GameObject&, const nlohmann::json&)>;
        using ComponentSerialiser = std::function<nlohmann::json(const GameObject&)>;

        // registers custom component's JSON loading and saving functions
        static void RegisterComponent(const std::string& type, ComponentLoader loader, ComponentSerialiser serialiser);

        // reconstructs scene and components from JSON data
        static engine4::Scene FromJson(const std::string& text);

        // converts scene and components into JSON data
        static std::string ToJson(const engine4::Scene& scene);

        // serialises scene and writes the resulting JSON to file
        static void Save(const engine4::Scene& scene, const std::filesystem::path& path);
    };
}
