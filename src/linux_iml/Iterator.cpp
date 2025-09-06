#include "vfs/linux_iml/Iterator.hpp"

namespace vfs {
namespace linux_iml {

Iterator::Iterator(const std::shared_ptr<IDirectory>& startDirectory) {
    this->_currentDirectory = startDirectory;
    this->_parentDirectory = startDirectory->getParentDirectory();
}

std::string Iterator::getCurrentPath() const {
    std::string path;

    std::shared_ptr<IDirectory> current = this->_currentDirectory;
    while (current != nullptr) {
        path = "/" + current->getName() + path;
        current = current->getParentDirectory();
    }

    return path;
}

}  // namespace linux_iml
}  // namespace vfs
