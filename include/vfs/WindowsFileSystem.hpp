#pragma once

#include <sstream>
#include <vector>

#include "vfs/IFileSystem.hpp"
#include "vfs/windows_iml/Directory.hpp"
#include "vfs/windows_iml/File.hpp"
#include "vfs/windows_iml/FileTree.hpp"

namespace vfs {

class WindowsFileSystem : public vfs::IFileSystem {
   private:
    std::unique_ptr<vfs::IFileTree> _fileTree;

   public:
    WindowsFileSystem(const char& nameDisk);

   public:
    void createFile(const std::string& path, const std::string& content) override;
    void deleteFile(const std::string& path) override;

    void createDirectory(const std::string& path) override;
    void deleteDirectory(const std::string& path) override;

    std::string readFile(const std::string& path) const override;
    void writeFile(const std::string& path, const std::string& content) override;

    std::shared_ptr<vfs::IDirectoryIterator> createIterator() const override;

    bool fileExists(const std::string& path) const override;
    bool directoryExists(const std::string& path) const override;

   private:
    std::vector<std::string> parsePath(const std::string& path) const;
    std::shared_ptr<IDirectoryIterator> moveIteratorToPath(const std::vector<std::string>& parsedPath) const;
};

}  // namespace vfs