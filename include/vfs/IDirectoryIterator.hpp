#pragma once

#include <memory>
#include <string>

#include "IDirectory.hpp"
#include "IFile.hpp"

namespace vfs {

class IDirectoryIterator {
   public:
    virtual ~IDirectoryIterator() = default;

   public:
    virtual bool fileExists(const std::string& fileName) const = 0;
    virtual bool subdirectoryExists(const std::string& directoryName) const = 0;

    virtual const IFile& getFile(const std::string& name) const = 0;
    virtual const IDirectory& getSubdirectory(const std::string& name) const = 0;

    virtual void goToParentDirectory() = 0;
    virtual void goToSubdirectory(const std::string& name) = 0;
    virtual std::string getCurrentPath() const = 0;
    virtual std::shared_ptr<IDirectory> getCurrentDirectory() const = 0;
};

}  // namespace vfs