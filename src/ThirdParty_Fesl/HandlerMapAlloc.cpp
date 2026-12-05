// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "Fesl/HandlerMap.h"
#include "Fesl/FeslUnknown_00425940.h"
#include "Fesl/AllocatorImpl.h"
#include <stdio.h>
#include <stdlib.h>

// FUNCTION: 0x00421420
void Fesl::HandlerMap::FUN_00421420(FeslHandlerNode **table, unsigned count)
{
    for (unsigned i = 0; i < count; ++i)
    {
        FeslHandlerNode *node = table[i];
        while (node)
        {
            FeslHandlerNode *current = node;
            node = node->next;
            if (!DAT_00C1D9E0)
                printf("no FESL allocator defined\n");
            if (DAT_00C1D9E0)
                DAT_00C1D9E0->vf08_Free(current, 0);
            else
                free(current);
        }
        table[i] = 0;
    }
}

// FUNCTION: 0x00421550
void *Fesl::CharBuffer::Allocate(size_t size)
{
    if (DAT_00C1D9E0 == 0)
        printf("no FESL allocator defined\n");
    if (DAT_00C1D9E0 != 0)
        return DAT_00C1D9E0->vf07_Allocate(size, 0);
    return malloc(size);
}
