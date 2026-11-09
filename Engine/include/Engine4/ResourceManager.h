#pragma once
#include <engine4/Engine.h>

#include <map>
#include <memory>
#include <string>

namespace engine4 {

    class Renderer;
    class Texture;
    class VFS;

    class ENGINE_API ResourceManager final {
    public:
        ResourceManager(VFS& files, Renderer& renderer);

        std::shared_ptr<const Texture> LoadTexture(const std::string& path);
        std::string LoadText(const std::string& path);

        bool RemoveTexture(const std::string& path);
        void Clear() noexcept;

    private:
        VFS& files_;
        Renderer& renderer_;
        std::map<std::string, std::shared_ptr<const Texture>> textures_;
    };

}