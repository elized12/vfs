#pragma once

#include "vfs/IDirectoryIterator.hpp"

namespace vfs {
namespace _detail {

class IteratorBase : public IDirectoryIterator {
   protected:
    std::shared_ptr<IDirectory> _currentDirectory;
    std::shared_ptr<IDirectory> _parentDirectory;

   public:
    virtual ~IteratorBase() = default;

   public:
    bool fileExists(const std::string& fileName) const override;
    bool subdirectoryExists(const std::string& directoryName) const override;

    const IFile& getFile(const std::string& name) const override;
    const IDirectory& getSubdirectory(const std::string& name) const override;

    void goToParentDirectory() override;
    void goToSubdirectory(const std::string& name) override;
    std::shared_ptr<IDirectory> getCurrentDirectory() const override;
    virtual std::string getCurrentPath() const = 0;
};

}  // namespace _detail
}  // namespace vfs