#pragma once
#include "Fesl/AllocatorImpl.h"
#include <stdio.h>
#include <stdlib.h>

namespace Fesl
{
// The container allocator is constructed from a debug name at 0x00443809.
// No state is written by the constructor. Allocation and release take their
// size directly, including at the root cleanup in 0x004422B0.
class ContainerAllocator
{
  public:
    ContainerAllocator()
    {
    }
    // 0x0041CE70 (`mov eax,ecx; ret 4`) is the named constructor, the copy
    // constructor and the assignment, folded: each stores nothing. Containers
    // call it out of line with "EASTL fixed_pool", "EASTL vector" and the like,
    // and with the source allocator when they are copied.
    explicit ContainerAllocator(const char *name);                  // 0x0041CE70
    ContainerAllocator(const ContainerAllocator &other);            // 0x0041CE70
    ContainerAllocator &operator=(const ContainerAllocator &other); // 0x0041CE70
    void *Allocate(unsigned bytes, int flags);                      // 0x0041CE80
    void Free(void *memory, unsigned bytes);                        // 0x0041CEC0
    __forceinline void *allocate(unsigned bytes, int flags = 0)
    {
        return Allocate(bytes, flags);
    }
    __forceinline void *allocate(unsigned bytes, unsigned, unsigned, int flags = 0)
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
