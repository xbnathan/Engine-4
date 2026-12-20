#pragma once
#include <Engine4/Engine.h>

#include <map>

namespace engine4 {

    class Renderer;
    class Texture;
    class VFS;

    // manages loading, caching and releasing game resources
    class ENGINE_API ResourceManager final {
    public:
        ResourceManager(VFS& files, Renderer& renderer);

        // loads texture or returns cached version if loaded already
        std::shared_ptr<const Texture> LoadTexture(const std::string& path);

        // loads text content from VFS
        std::string LoadText(const std::string& path);

        bool RemoveTexture(const std::string& path);

        // releases all cached textures
        void Clear() noexcept;

    private:
        VFS& files_;
        Renderer& renderer_;

        // stores loaded textures using their relative file paths
        std::map<std::string, std::shared_ptr<const Texture>> textures_;
    };

}
