#pragma once

#include <stack>

#include "vfs/_detail/IteratorBase.hpp"

namespace vfs {
namespace windows_iml {

class Iterator : public vfs::_detail::IteratorBase {
   public:
    Iterator(const std::shared_ptr<IDirectory>& startDirectory);

   public:
    std::string getCurrentPath() const override;
};

}  // namespace windows_iml
}  // namespace vfs
