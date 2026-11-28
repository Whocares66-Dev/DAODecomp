#pragma once

#include "Fesl/Allocator.h"
#include "Fesl/FeslUnknown_00431180.h"
#include <stdio.h>
#include <stdlib.h>

extern Fesl::Allocator *DAT_00C1D9E0;

namespace Fesl
{

class FeslUnknown_0042F830;

// Secondary interface at 0x00AE282C. The factory 0x0042B8B0 stores
// the service hub at +4 relative to this subobject.
class FeslUnknown_00421660 : public FeslUnknown_00431180
{
  public:
    explicit __forceinline FeslUnknown_00421660(FeslUnknown_0042F830 *owner) : hub(owner)
    {
    }
    virtual __forceinline ~FeslUnknown_00421660()
    {
    } // 0x00421660, scalar deleting destructor
    virtual __forceinline FeslUnknown_0042F830 *GetHub()
    {
        return hub;
    } // 0x00A222A0, folded getter

    static __forceinline void operator delete(void *memory)
    {
        if (!DAT_00C1D9E0)
            printf("no FESL allocator defined\n");
        if (DAT_00C1D9E0)
            DAT_00C1D9E0->vf08_Free(memory, 0);
        else
            free(memory);
    }

  private:
    FeslUnknown_0042F830 *hub;
};

typedef char FeslUnknown_00421660_size[sizeof(FeslUnknown_00421660) == 8 ? 1 : -1];

} // namespace Fesl
