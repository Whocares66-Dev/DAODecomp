#pragma once
#include "Fesl/FeslUnknown_0041D430.h"

namespace Fesl
{

// Handler 6 in 0x00432E20: 0x10 bytes, vftable 0x00AE4D98 (OnDeactivate is the folded one-argument no-op).
class FeslUnknown_00431CE0 : public FeslUnknown_0041D430
{
  public:
    virtual void OnActivate(int arg); // 0x00431CE0
    virtual void OnDeactivate(unsigned nextKey)
    {
    }
    virtual void vf20(); // 0x00431D30: the FESL connection reached state 4
};

typedef char FeslUnknown_00431CE0_size[sizeof(FeslUnknown_00431CE0) == 0x10 ? 1 : -1];

} // namespace Fesl
