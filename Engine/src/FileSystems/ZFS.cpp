#include <Engine4/FileSystems/ZFS.h>
#include "FilePathUtil.h"

#include <miniz.h>


namespace engine4 
{
    // manages underlying ZIP archive
    struct ZFS::Impl 
    {
        mz_zip_archive archive{};

        explicit Impl(const std::filesystem::path& path) 
        {
            // open ZIP archive for reading
            if (!mz_zip_reader_init_file(&archive, path.string().c_str(), 0))
                throw std::runtime_error("Cannot open resource ZIP: " + path.string());
        }

        // releases the ZIP archive when the implementation is destroyed
        ~Impl() { mz_zip_reader_end(&archive); }
    };

    // opens ZIP archive and normalises optional root directory
    ZFS::ZFS(const std::filesystem::path& archive, const std::string& root) : impl_(std::make_unique<Impl>(archive)), root_(root.empty() ? "" : RelativePath(root) + '/') {}

    ZFS::~ZFS() = default;

    // combines archive root with requested relative path
    std::string ZFS::ResolvePath(const std::string& path) const { return root_ + RelativePath(path); }

    // ZIP archives are read only
    void ZFS::CreateDirectory(const std::string& path)
    {
        throw std::runtime_error("Cannot create directories in a read-only ZIP filesystem");
    }

    // checks whether file exists inside ZIP archive
    bool ZFS::Exists(const std::string& path) const 
    {
        const auto entry = ResolvePath(path);
        const auto index = mz_zip_reader_locate_file(&impl_->archive, entry.c_str(), nullptr, MZ_ZIP_FLAG_CASE_SENSITIVE);

        // ensure entry exists and isn't directory
        return index >= 0 && !mz_zip_reader_is_file_a_directory(&impl_->archive, index);
    }

    // reads and decompresses file from ZIP archive
    std::vector<std::byte> ZFS::ReadFile(const std::string& path) const 
    {
        const auto entry = ResolvePath(path);
        const auto index = mz_zip_reader_locate_file(&impl_->archive, entry.c_str(), nullptr, MZ_ZIP_FLAG_CASE_SENSITIVE);

        mz_zip_archive_file_stat info{};

        // ensure entry exists and refers to file
        if (index < 0 || !mz_zip_reader_file_stat(&impl_->archive, index, &info) || info.m_is_directory)
            throw std::runtime_error("Resource not found in ZIP: " + entry);

        // prevent attempting to allocate more memory than system can represent
        if (info.m_uncomp_size > std::numeric_limits<std::size_t>::max())
            throw std::runtime_error("ZIP resource is too large: " + entry);

        // allocate buffer large enough to hold decompressed file
        std::vector<std::byte> data(static_cast<std::size_t>(info.m_uncomp_size));
        std::byte emptyBuffer{};
        void* buffer = data.empty() ? &emptyBuffer : data.data();

        // decompress archive entry into allocated buffer
        if (!mz_zip_reader_extract_to_mem(&impl_->archive, index, buffer, data.size(), 0))
            throw std::runtime_error("Cannot decompress ZIP resource: " + entry);

        return data;
    }

    // ZIP archives are read-only
    void ZFS::WriteFile(const std::string& path, const std::vector<std::byte>& data)
    {
        throw std::runtime_error("Cannot write files to a read-only ZIP filesystem");
    }
}
