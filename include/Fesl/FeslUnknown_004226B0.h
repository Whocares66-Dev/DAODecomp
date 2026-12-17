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
    TransactionPayload()
    {
        size = 0;
        expectedSize = 0;
        data = 0;
    }

    ~TransactionPayload()
    {
        if (!DAT_00C1D9E0)
            printf("no FESL allocator defined\n");
        DAT_00C1D9E0->vf08_Free(data, 1);
        size = 0;
        expectedSize = 0;
        data = 0;
    }

    static void *operator new(size_t size)
    {
        if (!DAT_00C1D9E0)
            printf("no FESL allocator defined\n");
        if (DAT_00C1D9E0)
            return DAT_00C1D9E0->vf07_Allocate(size, 0);
        return malloc(size);
    }

    static void operator delete(void *memory)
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
    char *data;
};

} // namespace Fesl
