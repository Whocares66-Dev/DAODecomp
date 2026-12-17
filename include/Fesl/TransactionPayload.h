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
        if (!g_feslAllocator)
            printf("no FESL allocator defined\n");
        g_feslAllocator->vf08_Free(data, 1);
        size = 0;
        expectedSize = 0;
        data = 0;
    }

    static void *operator new(size_t size)
    {
        if (!g_feslAllocator)
            printf("no FESL allocator defined\n");
        if (g_feslAllocator)
            return g_feslAllocator->vf07_Allocate(size, 0);
        return malloc(size);
    }

    static void operator delete(void *memory)
    {
        if (!g_feslAllocator)
            printf("no FESL allocator defined\n");
        if (g_feslAllocator)
            g_feslAllocator->vf08_Free(memory, 0);
        else
            free(memory);
    }

    int expectedSize;
    unsigned size;
    char *data;
};

} // namespace Fesl
