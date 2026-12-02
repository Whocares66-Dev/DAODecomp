#pragma once
#include "Fesl/FeslUnknown_0041D430.h"

namespace Fesl
{

// Handler 17 in 0x00432E20: 0x10 bytes, vftable 0x00AE5008 (scalar deleting destructor 0x004322C0, shared by the
// 0x10-byte handlers; vf50 is the folded no-op 0x005BDCF0).
class FeslUnknown_00431EC0 : public FeslUnknown_0041D430
{
  public:
    virtual void OnActivate(int arg)
    {
    }
    virtual void OnDeactivate(unsigned nextKey)
    {
    }
    virtual void vf18(); // 0x00431EC0: enters state 4
    virtual void vf50()
    {
    }
};

typedef char FeslUnknown_00431EC0_size[sizeof(FeslUnknown_00431EC0) == 0x10 ? 1 : -1];

} // namespace Fesl
