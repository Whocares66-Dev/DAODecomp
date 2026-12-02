#pragma once
#include "Fesl/FeslUnknown_0041D430.h"

namespace Fesl
{

// Handler 0 in 0x00432E20: 0x10 bytes, vftable 0x00AE4C38 (scalar deleting destructor 0x004322C0, shared by the
// 0x10-byte handlers). Handler 18 (FeslUnknown_00431EF0, 0x00AE5280) has the same vf14/vf18 pointers.
class FeslUnknown_00431F00 : public FeslUnknown_0041D430
{
  public:
    virtual void OnActivate(int arg)
    {
    }
    virtual void OnDeactivate(unsigned nextKey)
    {
    }
    virtual void vf14(); // 0x00431EF0: enters state 1
    virtual void vf18(); // 0x00431F00: enters state 2
};

typedef char FeslUnknown_00431F00_size[sizeof(FeslUnknown_00431F00) == 0x10 ? 1 : -1];

} // namespace Fesl
