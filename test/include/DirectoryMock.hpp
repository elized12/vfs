#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include "vfs/IDirectory.hpp"

class DirectoryMock : public vfs::IDirectory {
   public:
    MOCK_METHOD(std::string, getName, (), (const, override));
    MOCK_METHOD(size_t, getSize, (), (const, override));
    MOCK_METHOD(std::vector<std::shared_ptr<vfs::IFile>>, getFiles, (), (const, override));
    MOCK_METHOD(void, addFile, (const std::string& fileName, const std::string& content), (override));
    MOCK_METHOD(void, addFile, (const std::shared_ptr<vfs::IFile>& file), (override));
    MOCK_METHOD(void, removeFile, (const std::string& fileName), (override));
    MOCK_METHOD(bool, fileExists, (const std::string& fileName), (const, override));

    MOCK_METHOD(bool, subdirectoryExists, (const std::string& dirName), (const, override));
    MOCK_METHOD(void, addSubdirectory, (const std::string& dirName), (override));
    MOCK_METHOD(void, addSubdirectory, (const std::shared_ptr<vfs::IDirectory>& directory), (override));
    MOCK_METHOD(void, removeSubdirectory, (const std::string& dirName), (override));
    MOCK_METHOD(std::vector<std::shared_ptr<vfs::IDirectory>>, getSubdirectories, (), (const, override));

    MOCK_METHOD(std::shared_ptr<vfs::IDirectory>, getSubdirectory, (const std::string& dirName), (const, override));
    MOCK_METHOD(std::shared_ptr<vfs::IFile>, getFile, (const std::string& fileName), (const, override));

    MOCK_METHOD(std::shared_ptr<vfs::IDirectory>, getParentDirectory, (), (const, override));
};
