#pragma once

#include <Engine4/FileSystem.h>
#include <Engine4/Engine.h>

#include <map>
#include <memory>
#include <string>
#include <vector>

namespace engine4 {

    class ENGINE_API VFS final {
    public:
        VFS() = default;

        VFS(const VFS&) = delete;
        VFS& operator=(const VFS&) = delete;

        VFS(VFS&&) noexcept = default;
        VFS& operator=(VFS&&) noexcept = default;

        void Mount(const std::string& name, std::unique_ptr<FileSystem> fileSystem);
        bool Unmount(const std::string& name);

        void CreateDirectory(const std::string& path);

        bool Exists(const std::string& path) const;
        std::vector<std::byte> ReadFile(const std::string& path) const;
        std::string ReadText(const std::string& path) const;
        void WriteFile(const std::string& path, const std::vector<std::byte>& data);

    private:
        using MountTable = std::map<std::string, std::unique_ptr<FileSystem>>;

        const FileSystem* Resolve(const std::string& path, std::string& relativePath) const;

        MountTable mounts_;
    };

}
