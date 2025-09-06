#include "vfs/WindowsFileSystem.hpp"

namespace vfs {

WindowsFileSystem::WindowsFileSystem(const char& nameDisk) {
    std::string root;
    root += nameDisk;
    root += ':';

    this->_fileTree = std::make_unique<vfs::windows_iml::FileTree>(root);
}

void WindowsFileSystem::createFile(const std::string& path, const std::string& content) {
    std::vector<std::string> parsedPath = this->parsePath(path);
    std::string fileName = std::move(parsedPath[parsedPath.size() - 1]);

    parsedPath.pop_back();

    std::shared_ptr<IDirectoryIterator> iterator = this->moveIteratorToPath(parsedPath);

    this->_fileTree->createFile(iterator, std::make_shared<vfs::windows_iml::File>(fileName, content));
}

void WindowsFileSystem::deleteFile(const std::string& path) {
    std::vector<std::string> parsedPath = this->parsePath(path);
    std::string fileName = std::move(parsedPath[parsedPath.size() - 1]);

    parsedPath.pop_back();

    std::shared_ptr<IDirectoryIterator> iterator = this->moveIteratorToPath(parsedPath);

    this->_fileTree->deleteFile(iterator, fileName);
}

void WindowsFileSystem::createDirectory(const std::string& path) {
    std::vector<std::string> parsedPath = this->parsePath(path);
    std::string directoryName = std::move(parsedPath[parsedPath.size() - 1]);

    parsedPath.pop_back();

    std::shared_ptr<IDirectoryIterator> iterator = this->moveIteratorToPath(parsedPath);
    std::shared_ptr<IDirectoryIterator> parent = iterator;
    std::shared_ptr<IDirectory> parentDirectory = nullptr;
    try {
        parent->goToParentDirectory();
        parentDirectory = parent->getCurrentDirectory();
    } catch (const std::runtime_error& ex) {
        parentDirectory = nullptr;
    }

    this->_fileTree->createDirectory(
        iterator,
        std::make_unique<vfs::windows_iml::Directory>(
            directoryName, parentDirectory));
}

void WindowsFileSystem::deleteDirectory(const std::string& path) {
    std::vector<std::string> parsedPath = this->parsePath(path);
    std::string directoryName = std::move(parsedPath[parsedPath.size() - 1]);

    parsedPath.pop_back();

    std::shared_ptr<IDirectoryIterator> iterator = this->moveIteratorToPath(parsedPath);

    this->_fileTree->deleteDirectory(iterator, directoryName);
}

std::string WindowsFileSystem::readFile(const std::string& path) const {
    std::vector<std::string> parsedPath = this->parsePath(path);
    std::string fileName = std::move(parsedPath[parsedPath.size() - 1]);

    parsedPath.pop_back();

    std::shared_ptr<IDirectoryIterator> iterator = this->moveIteratorToPath(parsedPath);
    return iterator->getFile(fileName).getContent();
}

void WindowsFileSystem::writeFile(const std::string& path, const std::string& content) {
    std::vector<std::string> parsedPath = this->parsePath(path);
    std::string fileName = std::move(parsedPath[parsedPath.size() - 1]);

    parsedPath.pop_back();

    std::shared_ptr<IDirectoryIterator> iterator = this->moveIteratorToPath(parsedPath);
    this->_fileTree->writeToFile(iterator, fileName, content);
}

std::shared_ptr<vfs::IDirectoryIterator> WindowsFileSystem::createIterator() const {
    return this->_fileTree->createIterator();
}

std::vector<std::string> WindowsFileSystem::parsePath(const std::string& path) const {
    std::stringstream stream(path);

    std::vector<std::string> parsedPath;

    std::string directoryName;
    while (std::getline(stream, directoryName, '\\')) {
        parsedPath.push_back(std::move(directoryName));
    }

    if (parsedPath.size() > 0) {
        if (parsedPath[0][parsedPath[0].size() - 1] == ':') {
            parsedPath[0].pop_back();
        } else {
            throw std::runtime_error("invalid path");
        }
    } else {
        throw std::runtime_error("path is empty");
    }

    return parsedPath;
}

std::shared_ptr<IDirectoryIterator> WindowsFileSystem::moveIteratorToPath(
    const std::vector<std::string>& parsedPath) const {
    std::shared_ptr<IDirectoryIterator> current = this->_fileTree->createIterator();

    for (int i = 1; i < parsedPath.size(); i++) {
        if (!current->subdirectoryExists(parsedPath[i])) {
            throw std::runtime_error("not found path");
        }

        current->goToSubdirectory(parsedPath[i]);
    }

    return current;
}

bool WindowsFileSystem::fileExists(const std::string& path) const {
    std::vector<std::string> parsedPath = this->parsePath(path);
    std::string fileName = std::move(parsedPath[parsedPath.size() - 1]);

    parsedPath.pop_back();

    std::shared_ptr<IDirectoryIterator> iterator = this->moveIteratorToPath(parsedPath);
    return iterator->fileExists(fileName);
}

bool WindowsFileSystem::directoryExists(const std::string& path) const {
    std::vector<std::string> parsedPath = this->parsePath(path);
    std::string directoryName = std::move(parsedPath[parsedPath.size() - 1]);

    parsedPath.pop_back();

    std::shared_ptr<IDirectoryIterator> iterator = this->moveIteratorToPath(parsedPath);
    return iterator->subdirectoryExists(directoryName);
}

}  // namespace vfs