#pragma once

#include <chrono>
#include <unordered_map>

namespace vfs {

class FileAttributes {
   public:
    std::time_t dateCreated;
    std::time_t dateUpdated;
    std::time_t dateLastAccess;

    bool hidden;
    bool readOnly;

    std::unordered_map<std::string, std::string> extra;
};

}  // namespace vfs