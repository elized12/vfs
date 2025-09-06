#pragma once

#include "LinuxFileAttributes.hpp"
#include "vfs/_detail/FileBase.hpp"

namespace vfs {
namespace linux_iml {

class File : public vfs::_detail::FileBase {
   public:
    File(const std::string& name, const std::string& content = "", std::unique_ptr<LinuxFileAttributes> attributes = nullptr);

   public:
    std::string getName() const override;
    size_t getSize() const override;
    std::string getContent() const override;
    void setContent(const std::string& content) override;
    std::unique_ptr<FileAttributes>& getAttributes() override;
};

}  // namespace linux_iml
}  // namespace vfs