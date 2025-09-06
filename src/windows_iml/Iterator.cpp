#include "vfs/windows_iml/Iterator.hpp"

namespace vfs {
namespace windows_iml {

std::string Iterator::getCurrentPath() const {
    std::string path;

    std::stack<std::shared_ptr<IDirectory>> directories;

    std::shared_ptr<IDirectory> current = this->_currentDirectory;
    while (current != nullptr) {
        directories.push(current);
        current = current->getParentDirectory();
    }

    if (!directories.empty()) {
        std::shared_ptr<IDirectory> directory = directories.top();
        directories.pop();

        path = directory->getName() + ':';
    }

    while (!directories.empty()) {
        std::shared_ptr<IDirectory> directory = directories.top();
        directories.pop();

        path = "\\" + directory->getName();
    }

    return path;
}

Iterator::Iterator(const std::shared_ptr<IDirectory>& startDirectory) {
    this->_currentDirectory = startDirectory;
    this->_parentDirectory = startDirectory->getParentDirectory();
}

}  // namespace windows_iml
}  // namespace vfs