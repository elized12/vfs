#pragma once

#include <chrono>

#include "vfs/FileAttributes.hpp"
#include "vfs/windows_iml/WindowsFileAttributes.hpp"

namespace vfs {
namespace windows_iml {

class WindowsFileAttributes : public FileAttributes {
   public:
    WindowsFileAttributes(const std::string& fileName = "");
};

}  // namespace windows_iml
}  // namespace vfs