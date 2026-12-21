#include <Engine4/FileSystems/DFS.h>
#include "FilePathUtil.h"

#include <fstream>

namespace engine4 
{
    DFS::DFS(std::filesystem::path root) : root_(std::filesystem::absolute(std::move(root)))
    {
        // ensure root directory exists before using filesystem
        if (!std::filesystem::is_directory(root_))
            throw std::runtime_error("Resource directory not found: " + root_.string());
    }

    std::filesystem::path DFS::ResolvePath(const std::string& path) const { return root_ / RelativePath(path); }

    bool DFS::Exists(const std::string& path) const { return std::filesystem::is_regular_file(ResolvePath(path)); }

    void DFS::CreateDirectory(const std::string& path) { std::filesystem::create_directories(ResolvePath(path)); }

    std::vector<std::byte> DFS::ReadFile(const std::string& path) const
    {
        // resolve virtual path to physical location
        const auto physicalPath = ResolvePath(path);

        if (!std::filesystem::is_regular_file(physicalPath))
            throw std::runtime_error("Resource file not found: " + physicalPath.string());

        // open file in binary mode and move to the end to determine its size
        std::ifstream file(physicalPath, std::ios::binary | std::ios::ate);

        if (!file)
            throw std::runtime_error("Cannot open resource file: " + physicalPath.string());

        // validate file size before allocating memory
        const auto size = file.tellg();

        if (size < 0 || static_cast<std::uintmax_t>(size) > std::numeric_limits<std::size_t>::max() || static_cast<std::uintmax_t>(size) > static_cast<std::uintmax_t>(std::numeric_limits<std::streamsize>::max()))
            throw std::runtime_error("Cannot determine resource size: " + physicalPath.string());

        // allocate buffer large enough to hold file data
        std::vector<std::byte> data(static_cast<std::size_t>(size));

        // return to beginning of file before reading
        file.seekg(0);

        if (!data.empty() && !file.read(reinterpret_cast<char*>(data.data()), static_cast<std::streamsize>(data.size())))
            throw std::runtime_error("Cannot read resource file: " + physicalPath.string());

        return data;
    }

    void DFS::WriteFile(const std::string& path, const std::vector<std::byte>& data)
    {
        // resolve virtual path to its physical location
        const auto physicalPath = ResolvePath(path);

        // create any missing parent directories
        std::filesystem::create_directories(physicalPath.parent_path());

        // open file in binary mode for writing
        std::ofstream file(physicalPath, std::ios::binary);

        if (!file)
            throw std::runtime_error("Cannot open file for writing: " + physicalPath.string());

        // write file data if buffer isn't empty
        if (!data.empty())
            file.write(reinterpret_cast<const char*>(data.data()), static_cast<std::streamsize>(data.size()));

        if (!file)
            throw std::runtime_error("Cannot write file: " + physicalPath.string());
    }

}
