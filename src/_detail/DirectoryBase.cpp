#include "vfs/_detail/DirectoryBase.hpp"

namespace vfs {
namespace _detail {

std::string DirectoryBase::getName() const {
    return this->_name;
}

size_t DirectoryBase::getSize() const {
    return this->_size;
}

std::vector<std::shared_ptr<IFile>> DirectoryBase::getFiles() const {
    std::vector<std::shared_ptr<IFile>> files;
    for (const auto& [name, filePtr] : this->_files) {
        files.push_back(filePtr);
    }

    return files;
}

std::vector<std::shared_ptr<IDirectory>> DirectoryBase::getSubdirectories() const {
    std::vector<std::shared_ptr<IDirectory>> directories;
    for (const auto& [name, dirPtr] : this->_subdirectories) {
        directories.push_back(dirPtr);
    }

    return directories;
}

void DirectoryBase::removeFile(const std::string& fileName) {
    auto filePosition = this->_files.find(fileName);
    if (filePosition == this->_files.end()) {
        throw std::runtime_error("File " + fileName + " : not exists");
    }

    filePosition->second.reset();
    this->_files.erase(filePosition);
}

bool DirectoryBase::fileExists(const std::string& fileName) const {
    auto filePosition = this->_files.find(fileName);
    if (filePosition == this->_files.end()) {
        return false;
    }

    return true;
}

void DirectoryBase::removeSubdirectory(const std::string& dirctoryName) {
    auto removeDirectoryPosition = this->_subdirectories.find(dirctoryName);
    if (removeDirectoryPosition == this->_subdirectories.end()) {
        throw std::runtime_error("DirectoryBase not exists");
    }

    this->_subdirectories.erase(removeDirectoryPosition);
}

bool DirectoryBase::subdirectoryExists(const std::string& directoryName) const {
    if (this->_subdirectories.find(directoryName) == this->_subdirectories.end()) {
        return false;
    }

    return true;
}

std::shared_ptr<IDirectory> DirectoryBase::getSubdirectory(const std::string& dirName) const {
    if (!this->subdirectoryExists(dirName)) {
        throw std::runtime_error("DirectoryBase not exists");
    }

    return this->_subdirectories.at(dirName);
}

std::shared_ptr<IDirectory> DirectoryBase::getParentDirectory() const {
    return this->_parentDirectory;
}

std::shared_ptr<IFile> DirectoryBase::getFile(const std::string& fileName) const {
    if (!this->fileExists(fileName)) {
        throw std::runtime_error("File not exists");
    }

    return this->_files.at(fileName);
}

}  // namespace _detail
}  // namespace vfs