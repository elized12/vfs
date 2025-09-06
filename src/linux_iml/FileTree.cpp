#include "vfs/linux_iml/FileTree.hpp"

namespace vfs {
namespace linux_iml {

FileTree::FileTree(const std::string& rootDirectory) {
    this->_root = std::make_shared<Directory>(rootDirectory);
}

std::shared_ptr<IDirectoryIterator> FileTree::createIterator() const {
    return std::make_shared<Iterator>(this->_root);
}

}  // namespace linux_iml
}  // namespace vfs