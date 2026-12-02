#pragma once
#include "Fesl/FeslUnknown_0041D430.h"

namespace Fesl
{

// The 0x10-byte handler with vftable 0x00AE4D40 in 0x00432E20 (scalar deleting destructor 0x004322C0, shared by the
// 0x10-byte handlers). It adds no members.
class FeslUnknown_004340E0 : public FeslUnknown_0041D430
{
  public:
    // 0x004340E0: asks the connection's state listeners to finish (slot 5); once none is busy, enters state 0x11.
    virtual void OnActivate(int value);
    virtual void OnDeactivate(unsigned nextKey) // folded one-argument no-op
    {
    }
};

typedef char FeslUnknown_004340E0_size[sizeof(FeslUnknown_004340E0) == 0x10 ? 1 : -1];

} // namespace Fesl
