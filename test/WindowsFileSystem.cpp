#include "vfs/WindowsFileSystem.hpp"

#include <gtest/gtest.h>

TEST(WindowsFileSystem, createFile) {
    std::string filePath = "C:\\test.cpp";
    std::string fileContent = "test";

    vfs::WindowsFileSystem fs('C');
    fs.createFile(filePath, fileContent);

    ASSERT_EQ(fs.readFile(filePath), fileContent);
}

TEST(WindowsFileSystem, createFile_fileAlreadyExists) {
    std::string filePath = "C:\\test.cpp";

    vfs::WindowsFileSystem fs('C');
    fs.createFile(filePath, "");

    ASSERT_THROW(fs.createFile(filePath, ""), std::runtime_error);
}

TEST(WindowsFileSystem, createFile_notExistsDirectory) {
    std::string filePath = "C:\\test\\test.cpp";

    vfs::WindowsFileSystem fs('C');
    ASSERT_THROW(fs.createFile(filePath, ""), std::runtime_error);
}

TEST(WindowsFileSystem, deleteFile) {
    std::string filePath = "C:\\test.cpp";

    vfs::WindowsFileSystem fs('C');
    fs.createFile(filePath, "test");

    fs.deleteFile(filePath);
    ASSERT_FALSE(fs.fileExists(filePath));
}

TEST(WindowsFileSystem, deleteFile_notExistsFile) {
    std::string filePath = "C:\\test.cpp";

    vfs::WindowsFileSystem fs('C');

    ASSERT_THROW(fs.deleteFile(filePath), std::runtime_error);
}

TEST(WindowsFileSystem, deleteFile_notExistsDirectory) {
    std::string filePath = "C:\\test\\test.cpp";

    vfs::WindowsFileSystem fs('C');
    ASSERT_THROW(fs.deleteFile(filePath), std::runtime_error);
}

TEST(WindowsFileSystem, createDirectory) {
    std::string directoryPath = "C:\\test";

    vfs::WindowsFileSystem fs('C');
    fs.createDirectory(directoryPath);

    ASSERT_TRUE(fs.directoryExists(directoryPath));
}

TEST(WindowsFileSystem, createDirectory_alreadyExistsDirectory) {
    std::string directoryPath = "C:\\test";

    vfs::WindowsFileSystem fs('C');
    fs.createDirectory(directoryPath);

    ASSERT_TRUE(fs.directoryExists(directoryPath));

    ASSERT_THROW(fs.createDirectory(directoryPath), std::runtime_error);
}

TEST(WindowsFileSystem, createDirectory_notExistsDirectoryInPath) {
    std::string directoryPath = "C:\\test\\test";

    vfs::WindowsFileSystem fs('C');
    ASSERT_THROW(fs.createDirectory(directoryPath), std::runtime_error);
}

TEST(WindowsFileSystem, readFile) {
    std::string filePath = "C:\\test.cpp";

    vfs::WindowsFileSystem fs('C');
    fs.createFile(filePath, "test");

    ASSERT_EQ(fs.readFile(filePath), "test");
}

TEST(WindowsFileSystem, readFile_notExists) {
    std::string filePath = "C:\\test.cpp";

    vfs::WindowsFileSystem fs('C');

    ASSERT_THROW(fs.readFile(filePath), std::runtime_error);
}

TEST(WindowsFileSystem, readFile_notInvalidatePath) {
    std::string filePath = "D:\\test.cpp";

    vfs::WindowsFileSystem fs('C');

    ASSERT_THROW(fs.readFile(filePath), std::runtime_error);
}

TEST(WindowsFileSystem, writeFile) {
    std::string filePath = "C:\\test.cpp";

    vfs::WindowsFileSystem fs('C');
    fs.createFile(filePath, "test");

    ASSERT_EQ(fs.readFile(filePath), "test");

    std::string newContent = "123";
    fs.writeFile(filePath, newContent);

    ASSERT_EQ(fs.readFile(filePath), newContent);
}

TEST(WindowsFileSystem, writeFile_notExists) {
    std::string filePath = "C:\\test.cpp";

    vfs::WindowsFileSystem fs('C');

    ASSERT_THROW(fs.writeFile(filePath, "test"), std::runtime_error);
}

TEST(WindowsFileSystem, writeFile_notInvalidatePath) {
    std::string filePath = "D:\\test.cpp";

    vfs::WindowsFileSystem fs('C');

    ASSERT_THROW(fs.writeFile(filePath, "test"), std::runtime_error);
}

TEST(WindowsFileSystem, fileExists) {
    std::string filePath = "C:\\test.cpp";

    vfs::WindowsFileSystem fs('C');
    fs.createFile(filePath, "test");

    ASSERT_TRUE(fs.fileExists(filePath));
}

TEST(WindowsFileSystem, fileExists_notExists) {
    std::string filePath = "C:\\test.cpp";

    vfs::WindowsFileSystem fs('C');

    ASSERT_FALSE(fs.fileExists(filePath));
}

TEST(WindowsFileSystem, fileExists_invalidatePath) {
    std::string filePath = "D:\\test.cpp";

    vfs::WindowsFileSystem fs('C');

    ASSERT_THROW(fs.fileExists(filePath), std::runtime_error);
}

TEST(WindowsFileSystem, directoryExists) {
    std::string directoryPath = "C:\\test";

    vfs::WindowsFileSystem fs('C');
    fs.createDirectory(directoryPath);

    ASSERT_TRUE(fs.directoryExists(directoryPath));
}

TEST(WindowsFileSystem, directoryExists_notExists) {
    std::string directoryPath = "C:\\test";

    vfs::WindowsFileSystem fs('C');

    ASSERT_FALSE(fs.directoryExists(directoryPath));
}

TEST(WindowsFileSystem, directoryExists_invalidatePath) {
    std::string directoryPath = "test";

    vfs::WindowsFileSystem fs('C');

    ASSERT_THROW(fs.directoryExists(directoryPath), std::runtime_error);
}