#pragma once

#include <Engine4/FileSystems/FileSystem.h>
#include <Engine4/Engine.h>

#include <map>

namespace engine4 
{
    // manages mounted filesystems and provides access to virtual files
    class ENGINE_API VFS final 
    {
    public:
        VFS() = default;

        VFS(const VFS&) = delete;
        VFS& operator=(const VFS&) = delete;

        VFS(VFS&&) noexcept = default;
        VFS& operator=(VFS&&) noexcept = default;

        // adds filesystem under specified mount name
        void Mount(const std::string& name, std::unique_ptr<FileSystem> fileSystem);

        // removes mounted filesystem
        bool Unmount(const std::string& name);

        void CreateDirectory(const std::string& path);

        bool Exists(const std::string& path) const;
        std::vector<std::byte> ReadFile(const std::string& path) const;
        std::string ReadText(const std::string& path) const;
        void WriteFile(const std::string& path, const std::vector<std::byte>& data);

    private:
        using MountTable = std::map<std::string, std::unique_ptr<FileSystem>>;

        // finds filesystem responsible for virtual path
        const FileSystem* Resolve(const std::string& path, std::string& relativePath) const;

        // stores mounted filesystems using mount names
        MountTable mounts_;
    };

}
