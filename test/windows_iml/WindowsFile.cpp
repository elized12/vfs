#include <gtest/gtest.h>

#include <chrono>
#include <memory>

#include "vfs/windows_iml/File.hpp"

TEST(WindowsFile, getName) {
    std::string name = "test.cpp";
    vfs::windows_iml::File file(name);

    ASSERT_EQ(file.getName(), name);
}

TEST(WindowsFile, getContent) {
    std::string content = "Hello world!";
    vfs::windows_iml::File file("test.cpp", content);

    ASSERT_EQ(file.getContent(), content);
}

TEST(WindowsFile, getSize) {
    std::string content = "Hello world!";
    vfs::windows_iml::File file("test.cpp", content);

    ASSERT_EQ(file.getSize(), content.size());
}

TEST(WindowsFile, setContent) {
    std::string content = "Hello world!";
    vfs::windows_iml::File file("test.cpp");
    file.setContent(content);

    ASSERT_EQ(file.getContent(), content);
}

TEST(WindowsFile, updateDateLastAccess) {
    std::time_t currentTime = 100;

    std::unique_ptr<vfs::windows_iml::WindowsFileAttributes> attribute = std::make_unique<vfs::windows_iml::WindowsFileAttributes>();
    attribute->dateLastAccess = currentTime;

    vfs::windows_iml::File file("test.cpp", "", std::move(attribute));
    file.getContent();

    ASSERT_LT(currentTime, file.getAttributes()->dateUpdated);
}

TEST(WindowsFile, dateCreated) {
    std::time_t dateCreated = 100;

    std::unique_ptr<vfs::windows_iml::WindowsFileAttributes> attribute = std::make_unique<vfs::windows_iml::WindowsFileAttributes>();
    attribute->dateCreated = dateCreated;

    vfs::windows_iml::File file("test.cpp", "", std::move(attribute));

    ASSERT_EQ(dateCreated, file.getAttributes()->dateCreated);
}

TEST(WindowsFile, dateUpdated) {
    std::time_t dateUpdated = 100;

    std::unique_ptr<vfs::windows_iml::WindowsFileAttributes> attribute = std::make_unique<vfs::windows_iml::WindowsFileAttributes>();
    attribute->dateUpdated = dateUpdated;

    vfs::windows_iml::File file("test.cpp", "", std::move(attribute));
    file.setContent("test");

    ASSERT_LT(dateUpdated, file.getAttributes()->dateUpdated);
}