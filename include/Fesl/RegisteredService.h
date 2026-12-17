#pragma once

#include "Fesl/AllocatorImpl.h"
#include <stdio.h>
#include <stdlib.h>

namespace Fesl
{

// Abstract service interface at 0x00AE1988. The service tables at
// 0x00AE2668, 0x00AE26A4, 0x00AE26C8, 0x00AE26E8 and 0x00AE270C
// share its scalar deleting destructor.
class RegisteredService
{
  public:
    virtual ~RegisteredService(); // 0x00421610
    RegisteredService();
    virtual void Initialize() = 0;
    virtual void Shutdown() = 0;
    virtual const char *Name() = 0;

    RegisteredService *next;
    RegisteredService *previous;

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
};

} // namespace Fesl
