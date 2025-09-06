#include "vfs/windows_iml/WindowsFileAttributes.hpp"

namespace vfs {
namespace windows_iml {

WindowsFileAttributes::WindowsFileAttributes(const std::string& fileName) {
    using sc = std::chrono::system_clock;

    this->dateCreated = sc::to_time_t(sc::now());
    this->dateUpdated = sc::to_time_t(sc::now());
    this->dateLastAccess = sc::to_time_t(sc::now());

    this->hidden = false;
    this->readOnly = false;

    this->extra["owner"] = "user";
    this->extra["creator"] = "user";
    this->extra["systemFile"] = "0";
    this->extra["archiveFile"] = "0";
}

}  // namespace windows_iml
}  // namespace vfs