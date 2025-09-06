#include <gtest/gtest.h>

#include <chrono>
#include <memory>

#include "vfs/windows_iml/Directory.hpp"
#include "vfs/windows_iml/File.hpp"

TEST(WindowsDirectory, getName) {
    std::string name = "test";
    vfs::windows_iml::Directory directory(name);

    ASSERT_EQ(directory.getName(), name);
}

TEST(WindowsDirectory, getSize_emptyDirectory) {
    std::string name = "test";
    vfs::windows_iml::Directory directory(name);

    ASSERT_EQ(directory.getSize(), 0);
}

TEST(WindowsDirectory, getSize) {
    std::string content = "test";
    std::shared_ptr<vfs::windows_iml::File> file = std::make_shared<vfs::windows_iml::File>("test.cpp", content);

    vfs::windows_iml::Directory directory("test");
    directory.addFile(file);

    ASSERT_EQ(directory.getSize(), file->getSize());
}

TEST(WindowsDirectory, fileExists) {
    std::string fileName = "test.cpp";
    std::shared_ptr<vfs::windows_iml::File> file = std::make_shared<vfs::windows_iml::File>(fileName);

    vfs::windows_iml::Directory directory("test");
    directory.addFile(file);

    ASSERT_TRUE(directory.fileExists(fileName));
}

TEST(WindowsDirectory, fileExists_notExists) {
    vfs::windows_iml::Directory directory("test");

    ASSERT_FALSE(directory.fileExists("test.cpp"));
}

TEST(WindowsDirectory, addFile) {
    std::string nameFile = "test.cpp";
    std::shared_ptr<vfs::windows_iml::File> file = std::make_shared<vfs::windows_iml::File>(nameFile);

    vfs::windows_iml::Directory directory("test");
    directory.addFile(file);

    ASSERT_TRUE(directory.fileExists(nameFile));
}

TEST(WindowsDirectory, addFile_fileAlreadyExistsWithName) {
    std::string nameFile = "test.cpp";
    std::shared_ptr<vfs::windows_iml::File> file = std::make_shared<vfs::windows_iml::File>(nameFile);

    std::shared_ptr<vfs::windows_iml::File> file2 = std::make_shared<vfs::windows_iml::File>(nameFile);

    vfs::windows_iml::Directory directory("test");
    directory.addFile(file);

    ASSERT_TRUE(directory.fileExists(nameFile));

    ASSERT_THROW(directory.addFile(file2), std::runtime_error);
}

TEST(WindowsDirectory, subdirectoryExists) {
    vfs::windows_iml::Directory directory("test");
    std::shared_ptr<vfs::windows_iml::Directory> directoryAdded = std::make_shared<vfs::windows_iml::Directory>("added");

    directory.addSubdirectory(directoryAdded);

    ASSERT_TRUE(directory.subdirectoryExists(directoryAdded->getName()));
}

TEST(WindowsDirectory, subdirectoryExists_notExists) {
    vfs::windows_iml::Directory directory("test");

    ASSERT_FALSE(directory.subdirectoryExists("test"));
}

TEST(WindowsDirectory, addSubdirectory) {
    std::shared_ptr<vfs::windows_iml::Directory> parent = std::make_shared<vfs::windows_iml::Directory>("parent");

    std::string directoryName = "child";
    std::shared_ptr<vfs::windows_iml::Directory> directoryAdded = std::make_shared<vfs::windows_iml::Directory>(directoryName, parent);

    parent->addSubdirectory(directoryAdded);

    ASSERT_TRUE(parent->subdirectoryExists(directoryAdded->getName()));
}

TEST(WindowsDirectory, addSubdirectory_SubdirectoryAlreadyExistsWithName) {
    std::shared_ptr<vfs::windows_iml::Directory> parent = std::make_shared<vfs::windows_iml::Directory>("parent");

    std::string directoryName = "child";
    std::shared_ptr<vfs::windows_iml::Directory> directoryAdded1 = std::make_shared<vfs::windows_iml::Directory>(directoryName, parent);
    std::shared_ptr<vfs::windows_iml::Directory> directoryAdded2 = std::make_shared<vfs::windows_iml::Directory>(directoryName, parent);

    parent->addSubdirectory(directoryAdded1);

    ASSERT_TRUE(parent->subdirectoryExists(directoryAdded1->getName()));

    ASSERT_THROW(parent->addSubdirectory(directoryAdded2), std::runtime_error);
}

TEST(WindowsDirectory, removeFile) {
    std::shared_ptr<vfs::windows_iml::File> file = std::make_shared<vfs::windows_iml::File>("test.cpp");

    std::shared_ptr<vfs::windows_iml::Directory> directory = std::make_shared<vfs::windows_iml::Directory>("test");
    directory->addFile(file);

    ASSERT_TRUE(directory->fileExists(file->getName()));

    directory->removeFile(file->getName());

    ASSERT_FALSE(directory->fileExists(file->getName()));
}

TEST(WindowsDirectory, removeFile_notExistFile) {
    std::shared_ptr<vfs::windows_iml::Directory> directory = std::make_shared<vfs::windows_iml::Directory>("test");

    ASSERT_THROW(directory->removeFile("test.cpp"), std::runtime_error);
}

TEST(WindowsDirectory, removeSubdirectory) {
    std::shared_ptr<vfs::windows_iml::Directory> directoryAdded = std::make_shared<vfs::windows_iml::Directory>("added");

    std::shared_ptr<vfs::windows_iml::Directory> directory = std::make_shared<vfs::windows_iml::Directory>("test");
    directory->addSubdirectory(directoryAdded);

    ASSERT_TRUE(directory->subdirectoryExists(directoryAdded->getName()));

    directory->removeSubdirectory(directoryAdded->getName());

    ASSERT_FALSE(directory->subdirectoryExists(directoryAdded->getName()));
}

TEST(WindowsDirectory, removeSubdirectory_notExistSubdirectory) {
    std::shared_ptr<vfs::windows_iml::Directory> directory = std::make_shared<vfs::windows_iml::Directory>("test");

    ASSERT_THROW(directory->removeSubdirectory("test"), std::runtime_error);
}

TEST(WindowsDirectory, getFiles) {
    std::shared_ptr<vfs::windows_iml::File> file = std::make_shared<vfs::windows_iml::File>("test.cpp");

    std::shared_ptr<vfs::windows_iml::Directory> directory = std::make_shared<vfs::windows_iml::Directory>("test");
    directory->addFile(file);

    ASSERT_TRUE(directory->fileExists(file->getName()));

    std::vector<std::shared_ptr<vfs::IFile>> files = directory->getFiles();

    ASSERT_EQ(files.size(), 1);
    ASSERT_EQ(files[0]->getName(), file->getName());
}

TEST(WindowsDirectory, getFiles_notExistsFiles) {
    std::shared_ptr<vfs::windows_iml::Directory> directory = std::make_shared<vfs::windows_iml::Directory>("test");

    std::vector<std::shared_ptr<vfs::IFile>> files = directory->getFiles();

    ASSERT_EQ(files.size(), 0);
}

TEST(WindowsDirectory, getSubdirectories) {
    std::shared_ptr<vfs::windows_iml::File> file = std::make_shared<vfs::windows_iml::File>("test.cpp");

    std::shared_ptr<vfs::windows_iml::Directory> directory = std::make_shared<vfs::windows_iml::Directory>("test");
    directory->addFile(file);

    ASSERT_TRUE(directory->fileExists(file->getName()));

    std::vector<std::shared_ptr<vfs::IFile>> files = directory->getFiles();

    ASSERT_EQ(files.size(), 1);
    ASSERT_EQ(files[0]->getName(), file->getName());
}

TEST(WindowsDirectory, getSubdirectories_notExistsSubdirectories) {
    std::shared_ptr<vfs::windows_iml::Directory> child = std::make_shared<vfs::windows_iml::Directory>("child");

    std::shared_ptr<vfs::windows_iml::Directory> parent = std::make_shared<vfs::windows_iml::Directory>("parent");
    parent->addSubdirectory(child);

    ASSERT_TRUE(parent->subdirectoryExists(child->getName()));

    std::vector<std::shared_ptr<vfs::IDirectory>> directories = parent->getSubdirectories();

    ASSERT_EQ(directories.size(), 1);
    ASSERT_EQ(directories[0]->getName(), child->getName());
}

TEST(WindowsDirectory, getParentDirectory) {
    std::shared_ptr<vfs::windows_iml::Directory> parent = std::make_shared<vfs::windows_iml::Directory>("parent");

    std::shared_ptr<vfs::windows_iml::Directory> child = std::make_shared<vfs::windows_iml::Directory>("child", parent);

    parent->addSubdirectory(child);

    ASSERT_TRUE(parent->subdirectoryExists(child->getName()));

    ASSERT_EQ(parent, child->getParentDirectory());
}

TEST(WindowsDirectory, getParentDirectory_notExistParent) {
    std::shared_ptr<vfs::windows_iml::Directory> child = std::make_shared<vfs::windows_iml::Directory>("child");

    ASSERT_EQ(nullptr, child->getParentDirectory());
}

TEST(WindowsDirectory, getFile) {
    std::shared_ptr<vfs::windows_iml::File> file = std::make_shared<vfs::windows_iml::File>("test.cpp");

    std::shared_ptr<vfs::windows_iml::Directory> directory = std::make_shared<vfs::windows_iml::Directory>("test");
    directory->addFile(file);

    ASSERT_TRUE(directory->fileExists(file->getName()));

    ASSERT_EQ(file, directory->getFile(file->getName()));
}

TEST(WindowsDirectory, getFile_notExistFile) {
    std::shared_ptr<vfs::windows_iml::Directory> directory = std::make_shared<vfs::windows_iml::Directory>("test");

    ASSERT_THROW(directory->getFile("test.cpp"), std::runtime_error);
}

TEST(WindowsDirectory, getSubdirectory) {
    std::shared_ptr<vfs::windows_iml::Directory> getDirectory = std::make_shared<vfs::windows_iml::Directory>("getted");

    std::shared_ptr<vfs::windows_iml::Directory> directory = std::make_shared<vfs::windows_iml::Directory>("test");
    directory->addSubdirectory(getDirectory);

    ASSERT_TRUE(directory->subdirectoryExists(getDirectory->getName()));

    ASSERT_EQ(getDirectory, directory->getSubdirectory(getDirectory->getName()));
}

TEST(WindowsDirectory, getSubdirectory_notExistSubdirectories) {
    std::shared_ptr<vfs::windows_iml::Directory> directory = std::make_shared<vfs::windows_iml::Directory>("test");

    ASSERT_THROW(directory->getSubdirectory("test"), std::runtime_error);
}
