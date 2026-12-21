#include <Engine4/Rendering/ResourceManager.h>
#include <Engine4/Rendering/Renderer.h>
#include <Engine4/Rendering/Texture.h>
#include <Engine4/FileSystems/VFS.h>

#include "../FileSystems/FilePathUtil.h"

namespace engine4 
{
    ResourceManager::ResourceManager(VFS& files, Renderer& renderer) : files_(files), renderer_(renderer) {}

    std::shared_ptr<const Texture> ResourceManager::LoadTexture(const std::string& path) 
    {
        // normalise path so equivalent paths use same cache entry
        auto key = RelativePath(path);

        // return existing texture if it has been loaded already
        if (const auto found = textures_.find(key); found != textures_.end())
            return found->second;

        // load texture data and create texture through renderer
        auto texture = std::shared_ptr<const Texture>(renderer_.CreateTexture(files_.ReadFile(key), std::filesystem::path(key).extension().string().substr(1)));

        // cache texture and return stored resource
        return textures_.insert_or_assign(key, std::move(texture)).first->second;
    }

    std::string ResourceManager::LoadText(const std::string& path) 
    {
        // normalise path before reading contents
        return files_.ReadText(RelativePath(path));
    }

    bool ResourceManager::RemoveTexture(const std::string& path) 
    {
        // remove cached texture and report whether entry was found
        return textures_.erase(RelativePath(path)) != 0;
    }

    void ResourceManager::Clear() noexcept 
    {
        // release all textures
        textures_.clear();
    }
}
