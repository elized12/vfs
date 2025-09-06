#include "vfs/_detail/IteratorBase.hpp"

namespace vfs {
namespace _detail {

bool IteratorBase::fileExists(const std::string& fileName) const {
    return _currentDirectory->fileExists(fileName);
}

bool IteratorBase::subdirectoryExists(const std::string& directoryName) const {
    return _currentDirectory->subdirectoryExists(directoryName);
}

const IFile& IteratorBase::getFile(const std::string& name) const {
    return *_currentDirectory->getFile(name);
}

const IDirectory& IteratorBase::getSubdirectory(const std::string& name) const {
    return *_currentDirectory->getSubdirectory(name);
}

void IteratorBase::goToParentDirectory() {
    if (this->_currentDirectory->getParentDirectory() == nullptr) {
        throw std::runtime_error("Already in root directory");
    }

    this->_currentDirectory = this->_currentDirectory->getParentDirectory();
    this->_parentDirectory = this->_currentDirectory->getParentDirectory();
}

void IteratorBase::goToSubdirectory(const std::string& name) {
    if (!this->_currentDirectory->subdirectoryExists(name)) {
        throw std::runtime_error("Subdirectory not exists");
    }

    this->_parentDirectory = this->_currentDirectory;
    this->_currentDirectory = this->_currentDirectory->getSubdirectory(name);
}

std::shared_ptr<IDirectory> IteratorBase::getCurrentDirectory() const {
    return this->_currentDirectory;
}

}  // namespace _detail
}  // namespace vfs