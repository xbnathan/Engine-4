#pragma once

#include <Engine4/FileSystems/FileSystem.h>
#include <Engine4/Engine.h>

namespace engine4 
{
    // provides file access through native filesystem
    class ENGINE_API DFS final : public FileSystem 
    {
    public:
        // sets root directory for file operations
        explicit DFS(std::filesystem::path root);

        bool Exists(const std::string& path) const override;
        void CreateDirectory(const std::string& path) override;
        std::vector<std::byte> ReadFile(const std::string& path) const override;
        void WriteFile(const std::string& path, const std::vector<std::byte>& data) override;


    private:
        // converts virtual path into physical filesystem path
        std::filesystem::path ResolvePath(const std::string& path) const;

        // root directory used for all file operations
        std::filesystem::path root_;
    };
}
