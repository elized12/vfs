#include "vfs/linux_iml/LinuxFileAttributes.hpp"

namespace vfs {
namespace linux_iml {

LinuxFileAttributes::LinuxFileAttributes(const std::string& fileName) {
    auto currentTime = std::chrono::system_clock::now();

    this->dateCreated = std::chrono::system_clock::to_time_t(currentTime);
    this->dateUpdated = std::chrono::system_clock::to_time_t(currentTime);
    this->dateLastAccess = std::chrono::system_clock::to_time_t(currentTime);

    if (fileName.size() > 1 && fileName[0] == '.') {
        this->hidden = true;
    } else {
        this->hidden = false;
    }

    this->readOnly = false;

    this->extra["permission"] = "644";
    this->extra["owner"] = "root";
    this->extra["group"] = "root";
}

}  // namespace linux_iml
}  // namespace vfs