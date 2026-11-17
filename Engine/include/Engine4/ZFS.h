#pragma once

#include <engine4/FileSystem.h>
#include <engine4/Engine.h>

#include <filesystem>
#include <memory>
#include <string>

namespace engine4 {

   class ENGINE_API ZFS final : public FileSystem {
   public:
       explicit ZFS(
           const std::filesystem::path& archive,
           const std::string& root = "");

       ~ZFS() override;

       ZFS(const ZFS&) = delete;
       ZFS& operator=(const ZFS&) = delete;

       void CreateDirectory(const std::string& path) override;

       bool Exists(const std::string& path) const override;
       std::vector<std::byte> ReadFile(const std::string& path) const override;

       void WriteFile(const std::string& path, const std::vector<std::byte>& data) override;

   private:
       struct Impl;

       std::string ResolvePath(const std::string& path) const;

       std::unique_ptr<Impl> impl_;
       std::string root_;
   };

}