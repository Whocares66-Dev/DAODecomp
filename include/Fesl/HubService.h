#pragma once

#include "Fesl/AllocatorImpl.h"
#include "Fesl/TxnService.h"
#include <stdio.h>
#include <stdlib.h>

class ServiceHubImpl;

namespace Fesl
{

// Secondary interface at 0x00AE282C. The factory 0x0042B8B0 stores
// the service hub at +4 relative to this subobject.
class HubService : public TxnService
{
  public:
    explicit HubService(::ServiceHubImpl *owner);
    virtual ~HubService(); // 0x00421660, scalar deleting destructor
    virtual ::ServiceHubImpl *GetHub()
    {
        return hub;
    } // 0x00A222A0, folded getter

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

  private:
    ::ServiceHubImpl *hub;
};

} // namespace Fesl
