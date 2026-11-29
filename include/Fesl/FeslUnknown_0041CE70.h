#pragma once
#include "Fesl/Allocator.h"
#include <stdio.h>
#include <stdlib.h>

extern Fesl::Allocator *DAT_00C1D9E0;

namespace Fesl
{
// The container allocator is constructed from a debug name at 0x00443809.
// No state is written by the constructor. Allocation and release take their
// size directly, including at the root cleanup in 0x004422B0.
class FeslUnknown_0041CE70
{
  public:
    FeslUnknown_0041CE70()
    {
    }
    explicit FeslUnknown_0041CE70(const char *name);      // 0x0041CE70
    void *Allocate(unsigned bytes, int flags);            // 0x0041CE80
    __forceinline void Free(void *memory, unsigned bytes) // 0x0041CEC0
    {
        deallocate(memory, bytes);
    }
    __forceinline void *allocate(unsigned bytes, int flags = 0)
    {
        return Allocate(bytes, flags);
    }
    static __forceinline void deallocate(void *memory, unsigned)
    {
        if (!DAT_00C1D9E0)
            printf("no FESL allocator defined\n");
        if (DAT_00C1D9E0)
            DAT_00C1D9E0->vf08_Free(memory, 0);
        else
            free(memory);
    }
};
} // namespace Fesl
