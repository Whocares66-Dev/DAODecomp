#pragma once
#include "Fesl/FeslUnknown_0041D430.h"

namespace Fesl
{

// Handler 15 in 0x00432E20: 0x10 bytes, vftable 0x00AE4FB0 (scalar deleting destructor 0x004322C0, shared by the
// 0x10-byte handlers).
class FeslUnknown_00433580 : public FeslUnknown_0041D430
{
  public:
    virtual void OnActivate(int arg); // 0x00433580: tells the connection's state listeners (slot 4)
    virtual void OnDeactivate(unsigned nextKey)
    {
    }
    virtual void vf0C(); // 0x00434B90
};

typedef char FeslUnknown_00433580_size[sizeof(FeslUnknown_00433580) == 0x10 ? 1 : -1];

} // namespace Fesl
