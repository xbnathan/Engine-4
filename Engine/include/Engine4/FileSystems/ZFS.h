#pragma once

#include <Engine4/FileSystems/FileSystem.h>
#include <Engine4/Engine.h>

namespace engine4 
{
    // provides read only access to files stored ZIP archives
    class ENGINE_API ZFS final : public FileSystem 
    {
    public:
        explicit ZFS(const std::filesystem::path& archive, const std::string& root = "");

        ~ZFS() override;

        ZFS(const ZFS&) = delete;
        ZFS& operator=(const ZFS&) = delete;

        void CreateDirectory(const std::string& path) override;

        bool Exists(const std::string& path) const override;
        std::vector<std::byte> ReadFile(const std::string& path) const override;
        void WriteFile(const std::string& path, const std::vector<std::byte>& data) override;

    private:
        struct Impl;

        // resolves virtual path relative to archive root
        std::string ResolvePath(const std::string& path) const;

        // stores ZIP implementation and optional archive root
        std::unique_ptr<Impl> impl_;
        std::string root_;
    };

}
