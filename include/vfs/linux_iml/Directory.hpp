#pragma once

#include <memory>
#include <unordered_map>

#include "vfs/_detail/DirectoryBase.hpp"
#include "vfs/linux_iml/File.hpp"

namespace vfs {
namespace linux_iml {

class Directory : public vfs::_detail::DirectoryBase {
   public:
    Directory(const std::string& name, const std::shared_ptr<IDirectory>& parent = nullptr);

   public:
    void addFile(const std::shared_ptr<IFile>& file) override;
    void addFile(const std::string& fileName, const std::string& content) override;

    void addSubdirectory(const std::shared_ptr<IDirectory>& directory) override;
    void addSubdirectory(const std::string& dirName) override;
};

}  // namespace linux_iml
}  // namespace vfs