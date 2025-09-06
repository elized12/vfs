#pragma once

#include <gmock/gmock.h>
#include <gtest/gtest.h>

#include "vfs/IDirectory.hpp"
#include "vfs/IDirectoryIterator.hpp"
#include "vfs/linux_iml/Iterator.hpp"

class IteratorMock : public vfs::IDirectoryIterator {
   public:
    MOCK_METHOD(bool, fileExists, (const std::string& fileName), (const, override));
    MOCK_METHOD(bool, subdirectoryExists, (const std::string& directoryName), (const, override));

    MOCK_METHOD(const vfs::IFile&, getFile, (const std::string& name), (const, override));
    MOCK_METHOD(const vfs::IDirectory&, getSubdirectory, (const std::string& name), (const, override));

    MOCK_METHOD(void, goToParentDirectory, (), (override));
    MOCK_METHOD(void, goToSubdirectory, (const std::string& name), (override));
    MOCK_METHOD(std::string, getCurrentPath, (), (const, override));

    MOCK_METHOD(std::shared_ptr<vfs::IDirectory>, getCurrentDirectory, (), (const, override));
};
