#pragma once

#include "Fesl/FeslUnknown_0041CE70.h"
#include "Fesl/TreeNode.h"

namespace Fesl
{
// The temporary EASTL set in 0x004437E0 owns 0x14-byte nodes (0x004422B0).
// Its header has the same sentinel and count offsets as the identifier set.
class FeslUnknown_004422B0
{
  public:
    explicit FeslUnknown_004422B0(const FeslUnknown_0041CE70 &allocator); // 0x004422F0
    __forceinline ~FeslUnknown_004422B0()
    {
        FUN_004422B0(sentinel.mpNodeParent);
    }

  private:
    void FUN_004422B0(FeslTreeNode *root); // 0x004422B0
    unsigned : 32;
    FeslTreeNode sentinel;
    unsigned count;
    FeslUnknown_0041CE70 allocator;
};
typedef char FeslUnknown_004422B0_size[sizeof(FeslUnknown_004422B0) == 0x1C ? 1 : -1];
} // namespace Fesl
