#pragma once

#include <Engine4/Scene.h>
#include <nlohmann/json.hpp>

#include <filesystem>
#include <string>
#include <functional>

namespace engine4 {
    // The JSON format belongs to the game. The engine scene does not depend on JSON.
    class SceneSerialiser final {
    public:

		// Creates a variable function that loads in custom components from the JSON file
        using ComponentLoader = std::function<void(GameObject&, const nlohmann::json&)>;
        // Same as loader but for saving components
        using ComponentSerialiser = std::function<nlohmann::json(const GameObject&)>;
        static void RegisterComponent(const std::string& type, ComponentLoader loader, ComponentSerialiser serialiser);

        static engine4::Scene FromJson(const std::string& text);
        static std::string ToJson(const engine4::Scene& scene);
        static void Save(const engine4::Scene& scene, const std::filesystem::path& path);
    };
}
