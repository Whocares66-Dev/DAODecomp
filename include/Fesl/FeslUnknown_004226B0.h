#pragma once

#include "Fesl/AllocatorImpl.h"
#include <stdio.h>
#include <stdlib.h>

namespace Fesl
{

// A FESL-allocated block owned by a pending transaction (+0x54). The scalar
// deleting destructor 0x004226B0 frees the block through allocator slot 8,
// clears the three words and releases the object through the FESL allocator.
class TransactionPayload
{
  public:
    __forceinline TransactionPayload()
    {
        size = 0;
        expectedSize = 0;
        data = 0;
    }

    __forceinline ~TransactionPayload()
    {
        if (!DAT_00C1D9E0)
            printf("no FESL allocator defined\n");
        DAT_00C1D9E0->vf08_Free(data, 1);
        size = 0;
        expectedSize = 0;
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

    int expectedSize;
    unsigned size;
    void *data;
};

typedef char FeslUnknown_004226B0_size[sizeof(TransactionPayload) == 0xC ? 1 : -1];

} // namespace Fesl
