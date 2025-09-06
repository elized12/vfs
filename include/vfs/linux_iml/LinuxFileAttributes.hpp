#pragma once

#include "vfs/FileAttributes.hpp"

namespace vfs {
namespace linux_iml {

class LinuxFileAttributes : public FileAttributes {
   public:
    LinuxFileAttributes(const std::string& fileName = "");
};

}  // namespace linux_iml
}  // namespace vfs