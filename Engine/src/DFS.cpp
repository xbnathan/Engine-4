#include <engine4/DFS.h>
#include "FilePathUtil.h"

#include <fstream>
#include <limits>
#include <stdexcept>
#include <utility>

namespace engine4 {

    DFS::DFS(std::filesystem::path root)
        : root_(std::filesystem::absolute(std::move(root))) {

        if (!std::filesystem::is_directory(root_))
            throw std::runtime_error("Resource directory not found: " + root_.string());
    }

    std::filesystem::path DFS::ResolvePath(
        const std::string& path) const {

        return root_ / RelativePath(path);
    }

    bool DFS::Exists(const std::string& path) const {
        return std::filesystem::is_regular_file(ResolvePath(path));
    }

    void DFS::CreateDirectory(const std::string& path)
    {
        std::filesystem::create_directories(ResolvePath(path));
    }

    std::vector<std::byte> DFS::ReadFile(
        const std::string& path) const {

        const auto physicalPath = ResolvePath(path);

        if (!std::filesystem::is_regular_file(physicalPath))
            throw std::runtime_error("Resource file not found: " + physicalPath.string());

        std::ifstream file(physicalPath, std::ios::binary | std::ios::ate);

        if (!file)
            throw std::runtime_error("Cannot open resource file: " + physicalPath.string());

        const auto size = file.tellg();

        if (size < 0 || static_cast<std::uintmax_t>(size) > std::numeric_limits<std::size_t>::max() ||
            static_cast<std::uintmax_t>(size) > static_cast<std::uintmax_t>(std::numeric_limits<std::streamsize>::max())) 
        {
            throw std::runtime_error("Cannot determine resource size: " + physicalPath.string());
        }

        std::vector<std::byte> data(static_cast<std::size_t>(size));

        file.seekg(0);

        if (!data.empty() &&
            !file.read(reinterpret_cast<char*>(data.data()),
                static_cast<std::streamsize>(data.size()))) {
            throw std::runtime_error("Cannot read resource file: " + physicalPath.string());
        }

        return data;
    }

    void DFS::WriteFile(const std::string& path, const std::vector<std::byte>& data)
    {
        const auto physicalPath = ResolvePath(path);

        std::filesystem::create_directories(physicalPath.parent_path());

        std::ofstream file(physicalPath, std::ios::binary);

        if (!file)
            throw std::runtime_error("Cannot open file for writing: " + physicalPath.string());

        if (!data.empty())
        {
            file.write(
                reinterpret_cast<const char*>(data.data()),
                static_cast<std::streamsize>(data.size()));
        }

        if (!file)
            throw std::runtime_error("Cannot write file: " + physicalPath.string());
    }

}