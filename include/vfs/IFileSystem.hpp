#pragma once

#include <memory>
#include <string>

#include "IDirectoryIterator.hpp"
#include "IFile.hpp"

namespace vfs {

class IFileSystem {
   public:
    virtual ~IFileSystem() = default;

   public:
    virtual std::shared_ptr<IDirectoryIterator> createIterator() const = 0;

    virtual void createFile(const std::string& path, const std::string& content) = 0;
    virtual void deleteFile(const std::string& path) = 0;
    virtual bool fileExists(const std::string& path) const = 0;
    virtual std::string readFile(const std::string& path) const = 0;
    virtual void writeFile(const std::string& path, const std::string& content) = 0;

    virtual void createDirectory(const std::string& path) = 0;
    virtual void deleteDirectory(const std::string& path) = 0;
    virtual bool directoryExists(const std::string& path) const = 0;
};

}  // namespace vfs