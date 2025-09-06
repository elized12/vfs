#include "vfs/windows_iml/FileTree.hpp"

namespace vfs {
namespace windows_iml {

FileTree::FileTree(const std::string& root) {
    this->_root = std::make_shared<Directory>(root);
}

std::shared_ptr<IDirectoryIterator> FileTree::createIterator() const {
    return std::make_shared<Iterator>(this->_root);
}

}  // namespace windows_iml
}  // namespace vfs