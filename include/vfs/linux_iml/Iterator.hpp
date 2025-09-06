#pragma once

#include <memory>

#include "vfs/_detail/IteratorBase.hpp"

namespace vfs {
namespace linux_iml {

class Iterator : public vfs::_detail::IteratorBase {
   public:
    Iterator(const std::shared_ptr<IDirectory>& startDirectory);

   public:
    std::string getCurrentPath() const override;
};

}  // namespace linux_iml
}  // namespace vfs