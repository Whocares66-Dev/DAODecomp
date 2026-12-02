#pragma once

#include "Fesl/FeslAlloc.h"

namespace Fesl
{

class FeslUnknown_0042C430;

// Base of the handlers registered in 0x00432E20. Its vftable at 0x00AE4C0C
// has the deleting destructor and two pure slots used by the dispatcher.
class FeslUnknown_004311C0
{
  public:
    virtual ~FeslUnknown_004311C0(); // 0x004311C0 (scalar deleting)
    virtual void OnActivate(int arg) = 0;
    virtual void OnDeactivate(unsigned nextKey) = 0;

    // Every handler's scalar deleting destructor frees through FESL::Free with the object size.
    static void operator delete(void *p, unsigned int size)
    {
        FESL::Free(p, size);
    }

    FeslUnknown_0042C430 *dispatcher;
    unsigned key;
};

typedef char FeslUnknown_004311C0_size[sizeof(FeslUnknown_004311C0) == 0xC ? 1 : -1];

} // namespace Fesl
