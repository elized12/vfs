#include "vfs/_detail/FileBase.hpp"

namespace vfs {
namespace _detail {

std::string FileBase::getName() const {
    return this->_name;
}

size_t FileBase::getSize() const {
    return this->_size;
}

std::string FileBase::getContent() const {
    return this->_content;
}

void FileBase::setContent(const std::string& content) {
    this->_content = content;
    this->_size = content.size();
}

std::unique_ptr<FileAttributes>& FileBase::getAttributes() {
    return this->_attributes;
}

}  // namespace _detail
}  // namespace vfs