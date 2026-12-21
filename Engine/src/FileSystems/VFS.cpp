#include <Engine4/FileSystems/VFS.h>
#include "FilePathUtil.h"

namespace engine4 
{
    // mounts filesystem using normalised mount name
    void VFS::Mount(const std::string& name, std::unique_ptr<FileSystem> fileSystem)
    {
        const auto key = MountName(name);

        // prevent mounting invalid filesystem
        if (!fileSystem)
            throw std::invalid_argument("Cannot mount a null filesystem: " + key);

        // prevent two filesystems from using same name
        if (!mounts_.try_emplace(key, std::move(fileSystem)).second)
            throw std::invalid_argument("Mount already exists: " + key);
    }

    // removes filesystem associated with specified mount name
    bool VFS::Unmount(const std::string& name) { return mounts_.erase(MountName(name)) != 0; }

    // creates directory inside filesystem responsible for supplied path
    void VFS::CreateDirectory(const std::string& path)
    {
        std::string relativePath;
        auto* fileSystem = const_cast<FileSystem*>(Resolve(path, relativePath));

        // ensure that path belongs to mounted filesystem
        if (!fileSystem)
            throw std::runtime_error("No resource mount for: " + path);

        fileSystem->CreateDirectory(relativePath);
    }

    // resolves virtual path into mounted filesystem and relative path
    const FileSystem* VFS::Resolve(const std::string& path, std::string& relativePath) const
    {
        const auto normalized = RelativePath(path);
        const auto slash = normalized.find('/');

        // virtual path must contain mount name followed by relative path
        if (slash == std::string::npos)
            return nullptr;

        // find filesystem registered under mount name
        const auto mount = mounts_.find(normalized.substr(0, slash));

        if (mount == mounts_.end())
            return nullptr;

        // remove mount name to obtain filesystem relative path
        relativePath = normalized.substr(slash + 1);

        return mount->second.get();
    }

    // checks whether file exists inside mounted filesystem
    bool VFS::Exists(const std::string& path) const
    {
        std::string relativePath;
        const auto* fileSystem = Resolve(path, relativePath);

        return fileSystem && fileSystem->Exists(relativePath);
    }

    // reads binary data from file inside mounted filesystem
    std::vector<std::byte> VFS::ReadFile(const std::string& path) const
    {
        std::string relativePath;
        const auto* fileSystem = Resolve(path, relativePath);

        // ensure that path belongs to mounted filesystem
        if (!fileSystem)
            throw std::runtime_error("No resource mount for: " + path);

        return fileSystem->ReadFile(relativePath);
    }

    // reads file and converts contents into string
    std::string VFS::ReadText(const std::string& path) const 
    {
        const auto data = ReadFile(path);

        // return empty string when file contains no data
        if (data.empty())
            return {};

        return std::string{ reinterpret_cast<const char*>(data.data()), data.size() };
    }

    // writes binary data to file inside mounted filesystem
    void VFS::WriteFile(const std::string& path, const std::vector<std::byte>& data)
    {
        std::string relativePath;
        auto* fileSystem = const_cast<FileSystem*>(Resolve(path, relativePath));

        // ensure that path belongs to mounted filesystem
        if (!fileSystem)
            throw std::runtime_error("No resource mount for: " + path);

        fileSystem->WriteFile(relativePath, data);
    }

}
