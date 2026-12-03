#pragma once

#include "Fesl/AllocatorImpl.h"
#include <stdio.h>
#include <stdlib.h>

extern Fesl::AllocatorImpl *DAT_00C1D9E0;

namespace Fesl
{

// A FESL-allocated block owned by a pending transaction (+0x54). The scalar
// deleting destructor 0x004226B0 frees the block through allocator slot 8,
// clears the three words and releases the object through the FESL allocator.
class FeslUnknown_004226B0
{
  public:
    __forceinline ~FeslUnknown_004226B0()
    {
        if (!DAT_00C1D9E0)
            printf("no FESL allocator defined\n");
        DAT_00C1D9E0->vf08_Free(data, 1);
        size = 0;
        unk00 = 0;
        data = 0;
    }

    static __forceinline void operator delete(void *memory)
    {
        if (!DAT_00C1D9E0)
            printf("no FESL allocator defined\n");
        if (DAT_00C1D9E0)
            DAT_00C1D9E0->vf08_Free(memory, 0);
        else
            free(memory);
    }

    int unk00;
    unsigned size;
    void *data;
};

typedef char FeslUnknown_004226B0_size[sizeof(FeslUnknown_004226B0) == 0xC ? 1 : -1];

} // namespace Fesl
