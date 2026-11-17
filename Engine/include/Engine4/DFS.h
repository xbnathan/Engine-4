#pragma once

#include <engine4/FileSystem.h>
#include <engine4/Engine.h>

#include <filesystem>

namespace engine4 {

    class ENGINE_API DFS final : public FileSystem {
    public:
        explicit DFS(std::filesystem::path root);

        bool Exists(const std::string& path) const override;
        void CreateDirectory(const std::string& path) override;
        std::vector<std::byte> ReadFile(const std::string& path) const override;
        void WriteFile(const std::string& path, const std::vector<std::byte>& data) override;


    private:
        std::filesystem::path ResolvePath(const std::string& path) const;

        std::filesystem::path root_;
    };

}
