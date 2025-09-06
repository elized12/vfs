#pragma once

#include "vfs/IFileTree.hpp"

namespace vfs {
namespace _detail {

class FileTreeBase : public IFileTree {
   protected:
    std::string _rootDirectory;
    std::shared_ptr<IDirectory> _root;

   public:
    ~FileTreeBase() = default;

   public:
    std::string getRootDirectory() const override;

    void createDirectory(
        const std::shared_ptr<IDirectoryIterator>& position,
        const std::shared_ptr<IDirectory>& directory) override;

    void deleteDirectory(
        const std::shared_ptr<IDirectoryIterator>& position,
        const std::string& directoryName) override;

    void createFile(
        const std::shared_ptr<IDirectoryIterator>& position,
        const std::shared_ptr<IFile>& file) override;

    void deleteFile(
        const std::shared_ptr<IDirectoryIterator>& position,
        const std::string& fileName) override;

    void writeToFile(const std::shared_ptr<IDirectoryIterator>& position, const std::string& fileName, const std::string& content) override;

    virtual std::shared_ptr<IDirectoryIterator> createIterator() const = 0;
};

}  // namespace _detail
}  // namespace vfs
