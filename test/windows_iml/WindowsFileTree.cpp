#include <gtest/gtest.h>

#include "DirectoryMock.hpp"
#include "FileMock.hpp"
#include "IteratorMock.hpp"
#include "vfs/windows_iml/FileTree.hpp"

TEST(WindowsFileTree, createDirectory) {
    std::shared_ptr<vfs::IDirectory> directoryAdded = std::make_shared<vfs::windows_iml::Directory>("added");

    std::shared_ptr<DirectoryMock> directoryMock = std::make_shared<DirectoryMock>();
    EXPECT_CALL(*directoryMock, subdirectoryExists(directoryAdded->getName())).WillRepeatedly(::testing::Return(false));
    EXPECT_CALL(*directoryMock, addSubdirectory(directoryAdded));

    std::shared_ptr<IteratorMock> iteratorMock = std::make_shared<IteratorMock>();
    EXPECT_CALL(*iteratorMock, getCurrentDirectory()).WillRepeatedly(::testing::Return(directoryMock));

    vfs::windows_iml::FileTree fileTree("C:");
    fileTree.createDirectory(iteratorMock, directoryAdded);
}

TEST(WindowsFileTree, createDirectory_subdirectoryWithNameAlreadyExsists) {
    std::shared_ptr<vfs::IDirectory> directoryAdded = std::make_shared<vfs::windows_iml::Directory>("added");

    std::shared_ptr<DirectoryMock> directoryMock = std::make_shared<DirectoryMock>();
    EXPECT_CALL(*directoryMock, subdirectoryExists(directoryAdded->getName())).WillRepeatedly(::testing::Return(true));

    std::shared_ptr<IteratorMock> iteratorMock = std::make_shared<IteratorMock>();
    EXPECT_CALL(*iteratorMock, getCurrentDirectory()).WillRepeatedly(::testing::Return(directoryMock));

    vfs::windows_iml::FileTree fileTree("C:");
    ASSERT_THROW(fileTree.createDirectory(iteratorMock, directoryAdded), std::runtime_error);
}

TEST(WindowsFileTree, createFile) {
    std::shared_ptr<vfs::IFile> fileAdded = std::make_shared<vfs::windows_iml::File>("added.txt");

    std::shared_ptr<DirectoryMock> directoryMock = std::make_shared<DirectoryMock>();
    EXPECT_CALL(*directoryMock, fileExists(fileAdded->getName())).WillRepeatedly(::testing::Return(false));
    EXPECT_CALL(*directoryMock, addFile(fileAdded));

    std::shared_ptr<IteratorMock> iteratorMock = std::make_shared<IteratorMock>();
    EXPECT_CALL(*iteratorMock, getCurrentDirectory()).WillRepeatedly(::testing::Return(directoryMock));

    vfs::windows_iml::FileTree fileTree("C:");

    fileTree.createFile(iteratorMock, fileAdded);
}

TEST(WindowsFileTree, createFile_fileWithNameAlreadyExists) {
    std::shared_ptr<vfs::IFile> fileAdded = std::make_shared<vfs::windows_iml::File>("added.txt");

    std::shared_ptr<DirectoryMock> directoryMock = std::make_shared<DirectoryMock>();
    EXPECT_CALL(*directoryMock, fileExists(fileAdded->getName())).WillRepeatedly(::testing::Return(true));

    std::shared_ptr<IteratorMock> iteratorMock = std::make_shared<IteratorMock>();
    EXPECT_CALL(*iteratorMock, getCurrentDirectory()).WillRepeatedly(::testing::Return(directoryMock));

    vfs::windows_iml::FileTree fileTree("C:");

    ASSERT_THROW(fileTree.createFile(iteratorMock, fileAdded), std::runtime_error);
}

TEST(WindowsFileTree, deleteFile) {
    std::shared_ptr<vfs::IFile> file = std::make_shared<vfs::windows_iml::File>("deleted.txt");

    std::shared_ptr<DirectoryMock> directoryMock = std::make_shared<DirectoryMock>();
    EXPECT_CALL(*directoryMock, fileExists(file->getName())).WillRepeatedly(::testing::Return(true));
    EXPECT_CALL(*directoryMock, removeFile(file->getName()));

    std::shared_ptr<IteratorMock> iteratorMock = std::make_shared<IteratorMock>();
    EXPECT_CALL(*iteratorMock, getCurrentDirectory()).WillRepeatedly(::testing::Return(directoryMock));

    vfs::windows_iml::FileTree fileTree("C:");
    fileTree.deleteFile(iteratorMock, file->getName());
}

TEST(WindowsFileTree, deleteFile_fileNotExists) {
    std::shared_ptr<vfs::IFile> file = std::make_shared<vfs::windows_iml::File>("deleted.txt");

    std::shared_ptr<DirectoryMock> directoryMock = std::make_shared<DirectoryMock>();
    EXPECT_CALL(*directoryMock, fileExists(file->getName())).WillRepeatedly(::testing::Return(false));

    std::shared_ptr<IteratorMock> iteratorMock = std::make_shared<IteratorMock>();
    EXPECT_CALL(*iteratorMock, getCurrentDirectory()).WillRepeatedly(::testing::Return(directoryMock));

    vfs::windows_iml::FileTree fileTree("C:");
    ASSERT_THROW(fileTree.deleteFile(iteratorMock, file->getName()), std::runtime_error);
}

TEST(WindowsFileTree, writeToFile) {
    std::string content = "test";
    std::shared_ptr<FileMock> file = std::make_shared<FileMock>();
    EXPECT_CALL(*file, setContent(content));

    std::shared_ptr<DirectoryMock> directoryMock = std::make_shared<DirectoryMock>();
    EXPECT_CALL(*directoryMock, fileExists(file->getName())).WillRepeatedly(::testing::Return(true));
    EXPECT_CALL(*directoryMock, getFile(file->getName())).WillRepeatedly(::testing::Return(file));

    std::shared_ptr<IteratorMock> iteratorMock = std::make_shared<IteratorMock>();
    EXPECT_CALL(*iteratorMock, getCurrentDirectory()).WillRepeatedly(::testing::Return(directoryMock));

    vfs::windows_iml::FileTree fileTree("C:");
    fileTree.writeToFile(iteratorMock, file->getName(), content);
}

TEST(WindowsFileTree, writeToFile_fileNotExists) {
    std::shared_ptr<vfs::IFile> file = std::make_shared<vfs::windows_iml::File>("test");

    std::shared_ptr<DirectoryMock> directoryMock = std::make_shared<DirectoryMock>();
    EXPECT_CALL(*directoryMock, fileExists("test")).WillRepeatedly(::testing::Return(false));

    std::shared_ptr<IteratorMock> iteratorMock = std::make_shared<IteratorMock>();
    EXPECT_CALL(*iteratorMock, getCurrentDirectory()).WillRepeatedly(::testing::Return(directoryMock));

    vfs::windows_iml::FileTree fileTree("C:");
    ASSERT_THROW(fileTree.writeToFile(iteratorMock, file->getName(), "content"), std::runtime_error);
}

TEST(WindowsFileTree, getRootDirectory) {
    vfs::windows_iml::FileTree fileTree("C:");
    ASSERT_EQ(fileTree.getRootDirectory(), "C:");
}