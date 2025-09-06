#include "vfs/LinuxFileSystem.hpp"

#include <gtest/gtest.h>

TEST(LinuxFileSystem, createFile) {
    std::string filePath = "/test.cpp";
    std::string fileContent = "test";

    vfs::LinuxFileSystem fs;
    fs.createFile(filePath, fileContent);

    ASSERT_EQ(fs.readFile(filePath), fileContent);
}

TEST(LinuxFileSystem, createFile_fileAlreadyExists) {
    std::string filePath = "/test.cpp";

    vfs::LinuxFileSystem fs;
    fs.createFile(filePath, "");

    ASSERT_THROW(fs.createFile(filePath, ""), std::runtime_error);
}

TEST(LinuxFileSystem, createFile_notExistsDirectory) {
    std::string filePath = "/test/test.cpp";

    vfs::LinuxFileSystem fs;
    ASSERT_THROW(fs.createFile(filePath, ""), std::runtime_error);
}

TEST(LinuxFileSystem, deleteFile) {
    std::string filePath = "/test.cpp";

    vfs::LinuxFileSystem fs;
    fs.createFile(filePath, "test");

    fs.deleteFile(filePath);
    ASSERT_FALSE(fs.fileExists(filePath));
}

TEST(LinuxFileSystem, deleteFile_notExistsFile) {
    std::string filePath = "/test.cpp";

    vfs::LinuxFileSystem fs;

    ASSERT_THROW(fs.deleteFile(filePath), std::runtime_error);
}

TEST(LinuxFileSystem, deleteFile_notExistsDirectory) {
    std::string filePath = "/test/test.cpp";

    vfs::LinuxFileSystem fs;
    ASSERT_THROW(fs.deleteFile(filePath), std::runtime_error);
}

TEST(LinuxFileSystem, createDirectory) {
    std::string directoryPath = "/test";

    vfs::LinuxFileSystem fs;
    fs.createDirectory(directoryPath);

    ASSERT_TRUE(fs.directoryExists(directoryPath));
}

TEST(LinuxFileSystem, createDirectory_alreadyExistsDirectory) {
    std::string directoryPath = "/test";

    vfs::LinuxFileSystem fs;
    fs.createDirectory(directoryPath);

    ASSERT_TRUE(fs.directoryExists(directoryPath));

    ASSERT_THROW(fs.createDirectory(directoryPath), std::runtime_error);
}

TEST(LinuxFileSystem, createDirectory_notExistsDirectoryInPath) {
    std::string directoryPath = "/test/test";

    vfs::LinuxFileSystem fs;
    ASSERT_THROW(fs.createDirectory(directoryPath), std::runtime_error);
}

TEST(LinuxFileSystem, readFile) {
    std::string filePath = "/test.cpp";

    vfs::LinuxFileSystem fs;
    fs.createFile(filePath, "test");

    ASSERT_EQ(fs.readFile(filePath), "test");
}

TEST(LinuxFileSystem, readFile_notExists) {
    std::string filePath = "/test.cpp";

    vfs::LinuxFileSystem fs;

    ASSERT_THROW(fs.readFile(filePath), std::runtime_error);
}

TEST(LinuxFileSystem, readFile_notInvalidatePath) {
    std::string filePath = "test.cpp";

    vfs::LinuxFileSystem fs;

    ASSERT_THROW(fs.readFile(filePath), std::runtime_error);
}

TEST(LinuxFileSystem, writeFile) {
    std::string filePath = "/test.cpp";

    vfs::LinuxFileSystem fs;
    fs.createFile(filePath, "test");

    ASSERT_EQ(fs.readFile(filePath), "test");

    std::string newContent = "123";
    fs.writeFile(filePath, newContent);

    ASSERT_EQ(fs.readFile(filePath), newContent);
}

TEST(LinuxFileSystem, writeFile_notExists) {
    std::string filePath = "/test.cpp";

    vfs::LinuxFileSystem fs;

    ASSERT_THROW(fs.writeFile(filePath, "test"), std::runtime_error);
}

TEST(LinuxFileSystem, writeFile_notInvalidatePath) {
    std::string filePath = "test.cpp";

    vfs::LinuxFileSystem fs;

    ASSERT_THROW(fs.writeFile(filePath, "test"), std::runtime_error);
}

TEST(LinuxFileSystem, fileExists) {
    std::string filePath = "/test.cpp";

    vfs::LinuxFileSystem fs;
    fs.createFile(filePath, "test");

    ASSERT_TRUE(fs.fileExists(filePath));
}

TEST(LinuxFileSystem, fileExists_notExists) {
    std::string filePath = "/test.cpp";

    vfs::LinuxFileSystem fs;

    ASSERT_FALSE(fs.fileExists(filePath));
}

TEST(LinuxFileSystem, fileExists_invalidatePath) {
    std::string filePath = "test.cpp";

    vfs::LinuxFileSystem fs;

    ASSERT_THROW(fs.fileExists(filePath), std::runtime_error);
}

TEST(LinuxFileSystem, directoryExists) {
    std::string directoryPath = "/test";

    vfs::LinuxFileSystem fs;
    fs.createDirectory(directoryPath);

    ASSERT_TRUE(fs.directoryExists(directoryPath));
}

TEST(LinuxFileSystem, directoryExists_notExists) {
    std::string directoryPath = "/test";

    vfs::LinuxFileSystem fs;

    ASSERT_FALSE(fs.directoryExists(directoryPath));
}

TEST(LinuxFileSystem, directoryExists_invalidatePath) {
    std::string directoryPath = "test";

    vfs::LinuxFileSystem fs;

    ASSERT_THROW(fs.directoryExists(directoryPath), std::runtime_error);
}