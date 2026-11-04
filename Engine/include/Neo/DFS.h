#pragma once

#include <Neo/FileSystem.h>
#include <Neo/Engine.h>

#include <filesystem>

namespace neo {

    class ENGINE_API DFS final : public FileSystem {
    public:
        explicit DFS(std::filesystem::path root);

        bool Exists(const std::string& path) const override;
        std::vector<std::byte> ReadFile(const std::string& path) const override;

    private:
        std::filesystem::path ResolvePath(const std::string& path) const;

        std::filesystem::path root_;
    };

}
