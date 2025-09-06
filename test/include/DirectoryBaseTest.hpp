#pragma once

#include <gmock/gmock.h>

#include "vfs/IFile.hpp"
#include "vfs/_detail/DirectoryBase.hpp"

class DirectoryBaseTest : public vfs::_detail::DirectoryBase {
   public:
    DirectoryBaseTest(const std::string& name = "", std::shared_ptr<vfs::IDirectory> parent = nullptr) {
        this->_name = name;
        this->_parentDirectory = parent;
        this->_size = 0;
    }

   public:
    MOCK_METHOD(void, addFile, (const std::shared_ptr<vfs::IFile>&), (override));
    MOCK_METHOD(void, addFile, (const std::string&, const std::string&), (override));
    MOCK_METHOD(void, addSubdirectory, (const std::shared_ptr<IDirectory>&), (override));
    MOCK_METHOD(void, addSubdirectory, (const std::string&), (override));
};