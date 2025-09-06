#pragma once

#include "vfs/_detail/FileTreeBase.hpp"
#include "vfs/windows_iml/Directory.hpp"
#include "vfs/windows_iml/Iterator.hpp"

namespace vfs {
namespace windows_iml {

class FileTree : public vfs::_detail::FileTreeBase {
   public:
    FileTree(const std::string& root);

   public:
    std::shared_ptr<IDirectoryIterator> createIterator() const override;
};

}  // namespace windows_iml
}  // namespace vfs