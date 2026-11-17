#include <engine4/ZFS.h>
#include "FilePathUtil.h"

#include <miniz.h>

#include <limits>
#include <stdexcept>

namespace engine4 {

    struct ZFS::Impl {
        mz_zip_archive archive{};

        explicit Impl(const std::filesystem::path& path) {
            if (!mz_zip_reader_init_file(&archive, path.string().c_str(), 0))
                throw std::runtime_error("Cannot open resource ZIP: " + path.string());
        }

        ~Impl() {
            mz_zip_reader_end(&archive);
        }
    };

    ZFS::ZFS(const std::filesystem::path& archive, const std::string& root)
        : impl_(std::make_unique<Impl>(archive)),
          root_(root.empty() ? "" : RelativePath(root) + '/') {
    }

    ZFS::~ZFS() = default;

    std::string ZFS::ResolvePath(const std::string& path) const {
        return root_ + RelativePath(path);
    }

    void ZFS::CreateDirectory(const std::string& path)
    {
        throw std::runtime_error("Cannot create directories in a read-only ZIP filesystem");
    }

    bool ZFS::Exists(const std::string& path) const {
        const auto entry = ResolvePath(path);
        const auto index = mz_zip_reader_locate_file(
            &impl_->archive, entry.c_str(), nullptr, MZ_ZIP_FLAG_CASE_SENSITIVE);

        return index >= 0 &&
            !mz_zip_reader_is_file_a_directory(&impl_->archive, index);
    }

    std::vector<std::byte> ZFS::ReadFile(
        const std::string& path) const {

        const auto entry = ResolvePath(path);
        const auto index = mz_zip_reader_locate_file(
            &impl_->archive, entry.c_str(), nullptr, MZ_ZIP_FLAG_CASE_SENSITIVE);

        mz_zip_archive_file_stat info{};

        if (index < 0 || !mz_zip_reader_file_stat(&impl_->archive, index, &info) || info.m_is_directory) {
            throw std::runtime_error("Resource not found in ZIP: " + entry);
        }

        if (info.m_uncomp_size > std::numeric_limits<std::size_t>::max())
            throw std::runtime_error("ZIP resource is too large: " + entry);

        std::vector<std::byte> data(static_cast<std::size_t>(info.m_uncomp_size));
        std::byte emptyBuffer{};
        void* buffer = data.empty() ? &emptyBuffer : data.data();

        if (!mz_zip_reader_extract_to_mem(&impl_->archive, index, buffer, data.size(), 0)) {
            throw std::runtime_error("Cannot decompress ZIP resource: " + entry);
        }

        return data;
    }

    void ZFS::WriteFile(const std::string& path, const std::vector<std::byte>& data)
    {
        throw std::runtime_error("Cannot write files to a read-only ZIP filesystem");
    }

}