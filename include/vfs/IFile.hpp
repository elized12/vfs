#pragma once

#include <string>

#include "vfs/FileAttributes.hpp"

namespace vfs {

class IFile {
   public:
    virtual ~IFile() = default;

   public:
    virtual std::string getName() const = 0;
    virtual size_t getSize() const = 0;
    virtual std::string getContent() const = 0;
    virtual void setContent(const std::string& content) = 0;
    virtual std::unique_ptr<FileAttributes>& getAttributes() = 0;
};

}  // namespace vfs