#include <gtest/gtest.h>

#include <chrono>
#include <memory>

#include "vfs/linux_iml/File.hpp"

TEST(LinuxFile, getName) {
    std::string name = "test.cpp";
    vfs::linux_iml::File file(name);

    ASSERT_EQ(file.getName(), name);
}

TEST(LinuxFile, getContent) {
    std::string content = "Hello world!";
    vfs::linux_iml::File file("test.cpp", content);

    ASSERT_EQ(file.getContent(), content);
}

TEST(LinuxFile, getSize) {
    std::string content = "Hello world!";
    vfs::linux_iml::File file("test.cpp", content);

    ASSERT_EQ(file.getSize(), content.size());
}

TEST(LinuxFile, setContent) {
    std::string content = "Hello world!";
    vfs::linux_iml::File file("test.cpp");
    file.setContent(content);

    ASSERT_EQ(file.getContent(), content);
}

TEST(LinuxFile, updateDateLastAccess) {
    std::time_t currentTime = 100;

    std::unique_ptr<vfs::linux_iml::LinuxFileAttributes> attribute = std::make_unique<vfs::linux_iml::LinuxFileAttributes>();
    attribute->dateLastAccess = currentTime;

    vfs::linux_iml::File file("test.cpp", "", std::move(attribute));
    file.getContent();

    ASSERT_LT(currentTime, file.getAttributes()->dateUpdated);
}

TEST(LinuxFile, dateCreated) {
    std::time_t dateCreated = 100;

    std::unique_ptr<vfs::linux_iml::LinuxFileAttributes> attribute = std::make_unique<vfs::linux_iml::LinuxFileAttributes>();
    attribute->dateCreated = dateCreated;

    vfs::linux_iml::File file("test.cpp", "", std::move(attribute));

    ASSERT_EQ(dateCreated, file.getAttributes()->dateCreated);
}

TEST(LinuxFile, dateUpdated) {
    std::time_t dateUpdated = 100;

    std::unique_ptr<vfs::linux_iml::LinuxFileAttributes> attribute = std::make_unique<vfs::linux_iml::LinuxFileAttributes>();
    attribute->dateUpdated = dateUpdated;

    vfs::linux_iml::File file("test.cpp", "", std::move(attribute));
    file.setContent("test");

    ASSERT_LT(dateUpdated, file.getAttributes()->dateUpdated);
}