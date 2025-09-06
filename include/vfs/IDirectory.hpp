#pragma once

#include <memory>
#include <string>
#include <vector>

#include "IFile.hpp"

namespace vfs {

class IDirectory {
   public:
    virtual ~IDirectory() = default;

   public:
    virtual std::string getName() const = 0;
    virtual size_t getSize() const = 0;

    virtual std::vector<std::shared_ptr<IFile>> getFiles() const = 0;
    virtual void addFile(const std::string& fileName, const std::string& content) = 0;
    virtual void addFile(const std::shared_ptr<IFile>& file) = 0;
    virtual void removeFile(const std::string& fileName) = 0;
    virtual bool fileExists(const std::string& fileName) const = 0;

    virtual bool subdirectoryExists(const std::string& directoryName) const = 0;
    virtual void addSubdirectory(const std::string& dirName) = 0;
    virtual void addSubdirectory(const std::shared_ptr<IDirectory>& directory) = 0;
    virtual void removeSubdirectory(const std::string& dirName) = 0;
    virtual std::vector<std::shared_ptr<IDirectory>> getSubdirectories() const = 0;

    virtual std::shared_ptr<IDirectory> getSubdirectory(const std::string& dirName) const = 0;
    virtual std::shared_ptr<IFile> getFile(const std::string& fileName) const = 0;

    virtual std::shared_ptr<IDirectory> getParentDirectory() const = 0;
};

}  // namespace vfs