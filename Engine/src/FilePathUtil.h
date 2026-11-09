#pragma once

#include <stdexcept>
#include <string>
// Private header helper functions to cleanup and normalise file paths.
// You shouldn't have to worry about this :)
namespace engine4 {

	// This function cleans up the supplied path to make sure it is a valid relative path.
	// e.g. "assets/./Sonic.png" and "assets/Sonic.png" produce the same key.
	// It also disallows absolute paths, parent traversal, and null bytes.
    inline std::string RelativePath(const std::string& path) {
        if (path.empty() || path.front() == '/' || path.find_first_of("\\:") != std::string::npos || path.find('\0') != std::string::npos)
            throw std::invalid_argument("Expected a relative path using '/': " + path);

        // Ignore repeated slashes and "." segments, so e.g.
        std::string result;
        std::size_t begin = 0;
        while (begin < path.size()) {
            const auto end = path.find('/', begin);
            const auto part = path.substr( begin, end == std::string::npos ? std::string::npos : end - begin );
            if (part == "..")
                throw std::invalid_argument("Parent traversal is not supported: " + path);
            if (!part.empty() && part != ".") {
                if (!result.empty()) result += '/';
                result += part;
            }
            if (end == std::string::npos) 
                break;
            begin = end + 1;
        }
        if (result.empty())
            throw std::invalid_argument("Expected a file or mount name: " + path);
        return result;
    }

    // Mounts are single names. Any remaining slash would describe a nested path.
    inline std::string MountName(const std::string& name) {
        auto result = RelativePath(name);
        if (result.find('/') != std::string::npos)
            throw std::invalid_argument("Mount names must be a single path segment: " + name);
        return result;
    }

}
