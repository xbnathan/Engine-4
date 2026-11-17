#include <engine4/VFS.h>
#include "FilePathUtil.h"

#include <stdexcept>
#include <utility>

namespace engine4 {

    void VFS::Mount(
        const std::string& name,
        std::unique_ptr<FileSystem> fileSystem) {

        const auto key = MountName(name);

        if (!fileSystem)
            throw std::invalid_argument("Cannot mount a null filesystem: " + key);

        if (!mounts_.try_emplace(key, std::move(fileSystem)).second)
            throw std::invalid_argument("Mount already exists: " + key);
    }

    bool VFS::Unmount(const std::string& name) {
        return mounts_.erase(MountName(name)) != 0;
    }

    void VFS::CreateDirectory(const std::string& path)
    {
        std::string relativePath;
        auto* fileSystem = const_cast<FileSystem*>(Resolve(path, relativePath));

        if (!fileSystem)
            throw std::runtime_error("No resource mount for: " + path);

        fileSystem->CreateDirectory(relativePath);
    }

    const FileSystem* VFS::Resolve(
        const std::string& path,
        std::string& relativePath) const {

        const auto normalized = RelativePath(path);
        const auto slash = normalized.find('/');

        if (slash == std::string::npos)
            return nullptr;

        const auto mount = mounts_.find(normalized.substr(0, slash));

        if (mount == mounts_.end())
            return nullptr;

        relativePath = normalized.substr(slash + 1);
        return mount->second.get();
    }

    bool VFS::Exists(const std::string& path) const {
        std::string relativePath;
        const auto* fileSystem = Resolve(path, relativePath);

        return fileSystem && fileSystem->Exists(relativePath);
    }

    std::vector<std::byte> VFS::ReadFile(
        const std::string& path) const {

        std::string relativePath;
        const auto* fileSystem = Resolve(path, relativePath);

        if (!fileSystem)
            throw std::runtime_error("No resource mount for: " + path);

        return fileSystem->ReadFile(relativePath);
    }

    std::string VFS::ReadText(const std::string& path) const {
        const auto data = ReadFile(path);

        if (data.empty())
            return {};

        return std::string{
            reinterpret_cast<const char*>(data.data()),
            data.size()
        };
    }

    void VFS::WriteFile(const std::string& path, const std::vector<std::byte>& data)
    {
        std::string relativePath;
        auto* fileSystem = const_cast<FileSystem*>(Resolve(path, relativePath));

        if (!fileSystem)
            throw std::runtime_error("No resource mount for: " + path);

        fileSystem->WriteFile(relativePath, data);
    }

}