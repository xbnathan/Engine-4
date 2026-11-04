#include <Neo/ResourceManager.h>
#include <Neo/Renderer.h>
#include <Neo/Texture.h>
#include <Neo/VFS.h>
#include "FilePathUtil.h"
#include <utility>

namespace neo {

    ResourceManager::ResourceManager(VFS& files, Renderer& renderer)
        : files_(files), renderer_(renderer) {
    }

    std::shared_ptr<const Texture> ResourceManager::LoadTexture(const std::string& path) {

        auto key = RelativePath(path);

        if (const auto found = textures_.find(key); found != textures_.end())
            return found->second;

        auto texture = std::shared_ptr<const Texture>(
            renderer_.CreateTexture(files_.ReadFile(key)));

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