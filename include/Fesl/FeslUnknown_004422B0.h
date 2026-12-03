#pragma once

#include "Fesl/ContainerAllocator.h"
#include "Fesl/TreeNode.h"

namespace Fesl
{
// The temporary EASTL set in 0x004437E0 owns 0x14-byte nodes (0x004422B0).
// Its header has the same sentinel and count offsets as the identifier set.
class TempIdSet
{
  public:
    explicit TempIdSet(const ContainerAllocator &allocator); // 0x004422F0
    __forceinline ~TempIdSet()
    {
        FUN_004422B0(sentinel.mpNodeParent);
    }

  private:
    void FUN_004422B0(FeslTreeNode *root); // 0x004422B0
    unsigned : 32;
    FeslTreeNode sentinel;
    unsigned count;
    ContainerAllocator allocator;
};
typedef char FeslUnknown_004422B0_size[sizeof(TempIdSet) == 0x1C ? 1 : -1];
} // namespace Fesl
