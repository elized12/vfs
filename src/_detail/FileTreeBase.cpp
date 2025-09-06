#include "vfs/_detail/FileTreeBase.hpp"

namespace vfs {
namespace _detail {

std::string FileTreeBase::getRootDirectory() const {
    return this->_root->getName();
}

void FileTreeBase::createDirectory(
    const std::shared_ptr<IDirectoryIterator>& position,
    const std::shared_ptr<IDirectory>& directory) {
    std::shared_ptr<IDirectory> current = position->getCurrentDirectory();
    if (current->subdirectoryExists(directory->getName())) {
        throw std::runtime_error("Directory already exists");
    }

    current->addSubdirectory(directory);
}

void FileTreeBase::deleteDirectory(
    const std::shared_ptr<IDirectoryIterator>& position,
    const std::string& directoryName) {
    std::shared_ptr<IDirectory> directory = position->getCurrentDirectory();
    if (!directory->subdirectoryExists(directoryName)) {
        throw std::runtime_error("Directory not exists");
    }

    directory->removeSubdirectory(directoryName);
}

void FileTreeBase::createFile(
    const std::shared_ptr<IDirectoryIterator>& position,
    const std::shared_ptr<IFile>& file) {
    std::shared_ptr<IDirectory> current = position->getCurrentDirectory();
    if (current->fileExists(file->getName())) {
        throw std::runtime_error("File already exists");
    }

    current->addFile(file);
}

void FileTreeBase::deleteFile(
    const std::shared_ptr<IDirectoryIterator>& position,
    const std::string& fileName) {
    std::shared_ptr<IDirectory> directory = position->getCurrentDirectory();
    if (!directory->fileExists(fileName)) {
        throw std::runtime_error("File not exists");
    }

    directory->removeFile(fileName);
}

void FileTreeBase::writeToFile(
    const std::shared_ptr<IDirectoryIterator>& position,
    const std::string& fileName,
    const std::string& content) {
    std::shared_ptr<IDirectory> directory = position->getCurrentDirectory();
    if (!directory->fileExists(fileName)) {
        throw std::runtime_error("File not exists");
    }

    directory->getFile(fileName)->setContent(content);
}

}  // namespace _detail
}  // namespace vfs