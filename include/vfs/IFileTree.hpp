#pragma once

#include <memory>
#include <string>

#include "IDirectory.hpp"
#include "IDirectoryIterator.hpp"
#include "IFile.hpp"

namespace vfs {

class IFileTree {
   public:
    virtual ~IFileTree() = default;

   public:
    virtual std::string getRootDirectory() const = 0;
    virtual std::shared_ptr<IDirectoryIterator> createIterator() const = 0;

    virtual void createFile(const std::shared_ptr<IDirectoryIterator>& position, const std::shared_ptr<IFile>& file) = 0;
    virtual void deleteFile(const std::shared_ptr<IDirectoryIterator>& position, const std::string& fileName) = 0;

    virtual void createDirectory(const std::shared_ptr<IDirectoryIterator>& position, const std::shared_ptr<IDirectory>& directory) = 0;
    virtual void deleteDirectory(const std::shared_ptr<IDirectoryIterator>& position, const std::string& dirName) = 0;

    virtual void writeToFile(const std::shared_ptr<IDirectoryIterator>& position, const std::string& fileName, const std::string& content) = 0;
};

}  // namespace vfs