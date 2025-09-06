#pragma once

#include <gmock/gmock.h>

#include "vfs/FileAttributes.hpp"
#include "vfs/IFile.hpp"

class FileMock : public vfs::IFile {
   public:
    MOCK_METHOD(std::string, getName, (), (const));
    MOCK_METHOD(size_t, getSize, (), (const));
    MOCK_METHOD(std::string, getContent, (), (const));
    MOCK_METHOD(void, setContent, (const std::string&), ());
    MOCK_METHOD(std::unique_ptr<vfs::FileAttributes>&, getAttributes, (), ());
};