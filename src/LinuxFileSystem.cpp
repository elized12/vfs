#include "vfs/LinuxFileSystem.hpp"

namespace vfs {

LinuxFileSystem::LinuxFileSystem() : _fileTree(std::make_unique<linux_iml::FileTree>("/")) {
}

void LinuxFileSystem::createFile(const std::string& path, const std::string& content) {
    std::vector<std::string> parsedPath = this->parsePath(path);
    std::string fileName = std::move(parsedPath[parsedPath.size() - 1]);

    parsedPath.pop_back();

    std::shared_ptr<IDirectoryIterator> iterator = this->moveIteratorToPath(parsedPath);

    this->_fileTree->createFile(
        iterator,
        std::make_shared<vfs::linux_iml::File>(fileName, content));
}

void LinuxFileSystem::deleteFile(const std::string& path) {
    std::vector<std::string> parsedPath = this->parsePath(path);
    std::string fileName = std::move(parsedPath[parsedPath.size() - 1]);

    parsedPath.pop_back();

    std::shared_ptr<IDirectoryIterator> iterator = this->moveIteratorToPath(parsedPath);

    this->_fileTree->deleteFile(
        iterator,
        fileName);
}

void LinuxFileSystem::createDirectory(const std::string& path) {
    std::vector<std::string> parsedPath = this->parsePath(path);
    std::string directoryName = std::move(parsedPath[parsedPath.size() - 1]);

    parsedPath.pop_back();

    std::shared_ptr<IDirectoryIterator> iterator = this->moveIteratorToPath(parsedPath);
    std::shared_ptr<IDirectoryIterator> parent = iterator;
    std::shared_ptr<IDirectory> parentDirectory;
    try {
        parent->goToParentDirectory();
        parentDirectory = parent->getCurrentDirectory();
    } catch (const std::runtime_error& ex) {
        parentDirectory = nullptr;
    }

    this->_fileTree->createDirectory(
        iterator,
        std::make_shared<vfs::linux_iml::Directory>(directoryName, parentDirectory));
}

void LinuxFileSystem::deleteDirectory(const std::string& path) {
    std::vector<std::string> parsedPath = this->parsePath(path);
    std::string directoryName = std::move(parsedPath[parsedPath.size() - 1]);

    parsedPath.pop_back();

    std::shared_ptr<IDirectoryIterator> iterator = this->moveIteratorToPath(parsedPath);

    this->_fileTree->deleteDirectory(
        iterator,
        directoryName);
}

std::string LinuxFileSystem::readFile(const std::string& path) const {
    std::vector<std::string> parsedPath = this->parsePath(path);
    std::string fileName = std::move(parsedPath[parsedPath.size() - 1]);

    parsedPath.pop_back();

    std::shared_ptr<IDirectoryIterator> iterator = this->moveIteratorToPath(parsedPath);

    return iterator->getFile(fileName).getContent();
}

void LinuxFileSystem::writeFile(const std::string& path, const std::string& content) {
    std::vector<std::string> parsedPath = this->parsePath(path);
    std::string fileName = std::move(parsedPath[parsedPath.size() - 1]);

    parsedPath.pop_back();

    std::shared_ptr<IDirectoryIterator> iterator = this->moveIteratorToPath(parsedPath);
    this->_fileTree->writeToFile(iterator, fileName, content);
}

std::shared_ptr<vfs::IDirectoryIterator> LinuxFileSystem::createIterator() const {
    return this->_fileTree->createIterator();
}

std::vector<std::string> LinuxFileSystem::parsePath(const std::string& path) const {
    std::vector<std::string> parsedPath;

    std::stringstream stream(path);

    // first directory
    std::string directoryName;
    std::getline(stream, directoryName, '/');
    if (!directoryName.empty()) {
        throw std::runtime_error("invalidate pathn not used root directory");
    }

    while (std::getline(stream, directoryName, '/')) {
        if (directoryName.empty()) {
            throw std::runtime_error("invalidate path : " + path);
        } else {
            parsedPath.push_back(std::move(directoryName));
        }
    }

    return parsedPath;
}

std::shared_ptr<IDirectoryIterator> LinuxFileSystem::moveIteratorToPath(const std::vector<std::string>& parsedPath) const {
    std::shared_ptr<IDirectoryIterator> iterator = this->createIterator();

    for (size_t i = 0; i < parsedPath.size(); i++) {
        if (!iterator->subdirectoryExists(parsedPath[i])) {
            throw std::runtime_error("invalid path");
        }

        iterator->goToSubdirectory(parsedPath[i]);
    }

    return iterator;
}

bool LinuxFileSystem::fileExists(const std::string& path) const {
    std::vector<std::string> parsedPath = this->parsePath(path);
    std::string fileName = std::move(parsedPath[parsedPath.size() - 1]);
    parsedPath.pop_back();

    std::shared_ptr<vfs::IDirectoryIterator> iterator = this->moveIteratorToPath(parsedPath);
    return iterator->fileExists(fileName);
}

bool LinuxFileSystem::directoryExists(const std::string& path) const {
    std::vector<std::string> parsedPath = this->parsePath(path);
    std::string directoryName = std::move(parsedPath[parsedPath.size() - 1]);
    parsedPath.pop_back();

    std::shared_ptr<vfs::IDirectoryIterator> iterator = this->moveIteratorToPath(parsedPath);
    return iterator->subdirectoryExists(directoryName);
}

}  // namespace vfs