#pragma once
#include <Engine4/Scene.h>
#include <filesystem>
#include <string>

namespace engine4 {
    // The JSON format belongs to the game. The engine scene does not depend on JSON.
    class SceneSerialiser final {
    public:
        static engine4::Scene FromJson(const std::string& text);
        static std::string ToJson(const engine4::Scene& scene);
        static void Save(const engine4::Scene& scene, const std::filesystem::path& path);
    };
}
