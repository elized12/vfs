#pragma once

#include "vfs/IFile.hpp"

namespace vfs {
namespace _detail {

class FileBase : public vfs::IFile {
   protected:
    std::string _name;
    std::string _content;
    size_t _size;
    std::unique_ptr<FileAttributes> _attributes;

   public:
    virtual ~FileBase() = default;

   public:
    std::string getName() const override;
    size_t getSize() const override;
    std::string getContent() const override;
    void setContent(const std::string& content) override;
    std::unique_ptr<FileAttributes>& getAttributes() override;
};

}  // namespace _detail
}  // namespace vfs