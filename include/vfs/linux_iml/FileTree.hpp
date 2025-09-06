#pragma once

#include "vfs/IDirectoryIterator.hpp"
#include "vfs/_detail/FileTreeBase.hpp"
#include "vfs/linux_iml/Directory.hpp"
#include "vfs/linux_iml/Iterator.hpp"

namespace vfs {
namespace linux_iml {

class FileTree : public vfs::_detail::FileTreeBase {
   public:
    FileTree(const std::string& root = "/");

   public:
    std::shared_ptr<IDirectoryIterator> createIterator() const override;
};

}  // namespace linux_iml
}  // namespace vfs