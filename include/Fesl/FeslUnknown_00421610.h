#pragma once

#include "Fesl/Allocator.h"
#include <stdio.h>
#include <stdlib.h>

extern Fesl::Allocator *DAT_00C1D9E0;

namespace Fesl
{

// Abstract service interface at 0x00AE1988. The service tables at
// 0x00AE2668, 0x00AE26A4, 0x00AE26C8, 0x00AE26E8 and 0x00AE270C
// share its scalar deleting destructor.
class FeslUnknown_00421610
{
  public:
    virtual ~FeslUnknown_00421610(); // 0x00421610
    __forceinline FeslUnknown_00421610() : next(0), previous(0)
    {
    }
    virtual void Initialize() = 0;
    virtual void Shutdown() = 0;
    virtual const char *Name() = 0;

    FeslUnknown_00421610 *next;
    FeslUnknown_00421610 *previous;

    static __forceinline void operator delete(void *memory)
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
