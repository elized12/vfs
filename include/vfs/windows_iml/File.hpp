#pragma once

#include "vfs/_detail/FileBase.hpp"
#include "vfs/windows_iml/WindowsFileAttributes.hpp"

namespace vfs {
namespace windows_iml {

class File : public vfs::_detail::FileBase {
   public:
    File(const std::string& name, const std::string& content = "", std::unique_ptr<WindowsFileAttributes> attributes = nullptr);

   public:
    std::string getName() const override;
    size_t getSize() const override;
    std::string getContent() const override;
    void setContent(const std::string& content) override;
    std::unique_ptr<FileAttributes>& getAttributes() override;
};

}  // namespace windows_iml
}  // namespace vfs