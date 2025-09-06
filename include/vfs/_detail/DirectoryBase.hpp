#pragma once

#include "vfs/IDirectory.hpp"

namespace vfs {
namespace _detail {

class DirectoryBase : public IDirectory {
   protected:
    std::unordered_map<std::string, std::shared_ptr<IFile>> _files;
    std::unordered_map<std::string, std::shared_ptr<IDirectory>> _subdirectories;
    std::shared_ptr<IDirectory> _parentDirectory;
    std::string _name;
    size_t _size;

   public:
    virtual ~DirectoryBase() = default;

   public:
    std::string getName() const override;
    size_t getSize() const override;
    std::vector<std::shared_ptr<IFile>> getFiles() const override;
    std::vector<std::shared_ptr<IDirectory>> getSubdirectories() const override;

    void removeFile(const std::string& fileName) override;
    bool fileExists(const std::string& fileName) const override;
    std::shared_ptr<IFile> getFile(const std::string& fileName) const override;

    void removeSubdirectory(const std::string& dirName) override;
    bool subdirectoryExists(const std::string& directoryName) const override;
    std::shared_ptr<IDirectory> getSubdirectory(const std::string& dirName) const override;
    std::shared_ptr<IDirectory> getParentDirectory() const override;

    virtual void addFile(const std::shared_ptr<IFile>& file) = 0;
    virtual void addFile(const std::string& fileName, const std::string& content) = 0;

    virtual void addSubdirectory(const std::shared_ptr<IDirectory>& directory) = 0;
    virtual void addSubdirectory(const std::string& dirName) = 0;
};

}  // namespace _detail
}  // namespace vfs