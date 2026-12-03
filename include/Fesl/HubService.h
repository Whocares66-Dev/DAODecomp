#pragma once

#include "Fesl/AllocatorImpl.h"
#include "Fesl/TxnService.h"
#include <stdio.h>
#include <stdlib.h>

extern Fesl::AllocatorImpl *DAT_00C1D9E0;

class ServiceHubImpl;

namespace Fesl
{

// Secondary interface at 0x00AE282C. The factory 0x0042B8B0 stores
// the service hub at +4 relative to this subobject.
class HubService : public TxnService
{
  public:
    explicit __forceinline HubService(::ServiceHubImpl *owner) : hub(owner)
    {
    }
    virtual __forceinline ~HubService()
    {
    } // 0x00421660, scalar deleting destructor
    virtual __forceinline ::ServiceHubImpl *GetHub()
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
    ::ServiceHubImpl *hub;
};

typedef char HubService_size[sizeof(HubService) == 8 ? 1 : -1];

} // namespace Fesl
