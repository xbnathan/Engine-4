#pragma once

#include <Neo/FileSystem.h>
#include <Neo/Engine.h>

#include <filesystem>
#include <memory>
#include <string>

namespace neo {

   class ENGINE_API ZFS final : public FileSystem {
   public:
       explicit ZFS(
           const std::filesystem::path& archive,
           const std::string& root = "");

       ~ZFS() override;

       ZFS(const ZFS&) = delete;
       ZFS& operator=(const ZFS&) = delete;

       bool Exists(const std::string& path) const override;
       std::vector<std::byte> ReadFile(const std::string& path) const override;

   private:
       struct Impl;

       std::string ResolvePath(const std::string& path) const;

       std::unique_ptr<Impl> impl_;
       std::string root_;
   };

}