#include "vfs/linux_iml/Directory.hpp"

namespace vfs {
namespace linux_iml {

Directory::Directory(
    const std::string& name,
    const std::shared_ptr<IDirectory>& parent) {
    this->_name = name;
    this->_parentDirectory = parent;
    this->_size = 0;
}

void Directory::addFile(const std::string& fileName, const std::string& content) {
    if (this->fileExists(fileName)) {
        throw std::runtime_error("File already exists: " + fileName);
    }

    std::shared_ptr<IFile> file = std::make_shared<File>(fileName, content);
    this->_files[fileName] = file;
    this->_size += file->getSize();
}

void Directory::addSubdirectory(const std::string& directoryName) {
    if (this->subdirectoryExists(directoryName)) {
        throw std::runtime_error("Directory already exists");
    }

    this->_subdirectories[directoryName] = std::make_shared<Directory>(directoryName);
}

void Directory::addFile(const std::shared_ptr<IFile>& file) {
    if (this->fileExists(file->getName())) {
        throw std::runtime_error("File already exists: " + file->getName());
    }

    this->_files[file->getName()] = file;
    this->_size += file->getSize();
}

void Directory::addSubdirectory(const std::shared_ptr<IDirectory>& directory) {
    if (this->subdirectoryExists(directory->getName())) {
        throw std::runtime_error("Directory already exists");
    }

    this->_size += directory->getSize();
    this->_subdirectories[directory->getName()] = directory;
}

}  // namespace linux_iml
}  // namespace vfs