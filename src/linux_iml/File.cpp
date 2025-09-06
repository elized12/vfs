#include "vfs/linux_iml/File.hpp"

namespace vfs {
namespace linux_iml {

File::File(const std::string& name, const std::string& content, std::unique_ptr<LinuxFileAttributes> attributes) {
    this->_size = content.size();
    this->_name = name;
    this->_content = content;

    if (attributes) {
        this->_attributes = std::move(attributes);
    } else {
        this->_attributes = std::make_unique<LinuxFileAttributes>(this->_name);
    }
}

std::string File::getName() const {
    return this->_name;
}

size_t File::getSize() const {
    return this->_size;
}

std::string File::getContent() const {
    using sc = std::chrono::system_clock;
    this->_attributes->dateLastAccess = sc::to_time_t(sc::now());

    return vfs::_detail::FileBase::getContent();
}

void File::setContent(const std::string& content) {
    using sc = std::chrono::system_clock;
    this->_attributes->dateUpdated = sc::to_time_t(sc::now());
    this->_attributes->dateLastAccess = sc::to_time_t(sc::now());

    vfs::_detail::FileBase::setContent(content);
}

std::unique_ptr<FileAttributes>& File::getAttributes() {
    return this->_attributes;
}

}  // namespace linux_iml
}  // namespace vfs