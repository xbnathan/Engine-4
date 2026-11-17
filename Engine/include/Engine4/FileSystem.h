#pragma once

#include <string>
#include <vector>
#include <cstddef>

namespace engine4 {

    // The VFS talks to this interface rather than directly to folders or ZIPs.
    // Each implementation receives a path relative to its own root, without
    // the virtual mount name.
    class FileSystem {
    public:
        virtual ~FileSystem() = default;
        virtual void CreateDirectory(const std::string& path) = 0;
        virtual bool Exists(const std::string& path) const = 0;
        virtual std::vector<std::byte> ReadFile(const std::string& path) const = 0;
        virtual void WriteFile(const std::string& path, const std::vector<std::byte>& data) = 0;
    };

}
