#include <engine4/ResourceManager.h>
#include <engine4/Renderer.h>
#include <engine4/Texture.h>
#include <engine4/VFS.h>
#include "FilePathUtil.h"
#include <utility>
#include <filesystem>

namespace engine4 {

    ResourceManager::ResourceManager(VFS& files, Renderer& renderer)
        : files_(files), renderer_(renderer) {
    }

    std::shared_ptr<const Texture> ResourceManager::LoadTexture(const std::string& path) {

        auto key = RelativePath(path);

        if (const auto found = textures_.find(key); found != textures_.end())
            return found->second;

        auto texture = std::shared_ptr<const Texture>(renderer_.CreateTexture(files_.ReadFile(key), std::filesystem::path(key).extension().string().substr(1)));

        return textures_.insert_or_assign(key, std::move(texture)).first->second;
    }

    std::string ResourceManager::LoadText(const std::string& path) {
        return files_.ReadText(RelativePath(path));
    }

    bool ResourceManager::RemoveTexture(const std::string& path) {
        return textures_.erase(RelativePath(path)) != 0;
    }

    void ResourceManager::Clear() noexcept {
        textures_.clear();
    }
}