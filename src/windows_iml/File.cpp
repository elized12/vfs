#include "vfs/windows_iml/File.hpp"

namespace vfs {
namespace windows_iml {

File::File(const std::string& name, const std::string& content, std::unique_ptr<WindowsFileAttributes> attributes) {
    this->_name = name;
    this->_content = content;
    this->_size = content.size();

    if (attributes) {
        this->_attributes = std::move(attributes);
    } else {
        this->_attributes = std::make_unique<WindowsFileAttributes>(name);
    }
}

std::string File::getName() const {
    return vfs::_detail::FileBase::getName();
}

size_t File::getSize() const {
    return vfs::_detail::FileBase::getSize();
}

std::string File::getContent() const {
    using sc = std::chrono::system_clock;
    vfs::_detail::FileBase::_attributes->dateLastAccess = sc::to_time_t(sc::now());

    return vfs::_detail::FileBase::getContent();
}

void File::setContent(const std::string& content) {
    using sc = std::chrono::system_clock;
    vfs::_detail::FileBase::_attributes->dateUpdated = sc::to_time_t(sc::now());

    return vfs::_detail::FileBase::setContent(content);
}

std::unique_ptr<FileAttributes>& File::getAttributes() {
    return vfs::_detail::FileBase::getAttributes();
}

}  // namespace windows_iml
}  // namespace vfs