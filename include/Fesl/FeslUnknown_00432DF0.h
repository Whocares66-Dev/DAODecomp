#pragma once
#include "Fesl/FeslUnknown_0041D430.h"

namespace Fesl
{

// The 0x14-byte handler with vftable 0x00AE50B8 in 0x00432E20 (allocated at 0x00432EAB).
class FeslUnknown_00432DF0 : public FeslUnknown_0041D430
{
  public:
    virtual ~FeslUnknown_00432DF0();            // 0x00432DF0 (scalar deleting)
    virtual void OnActivate(int value);         // 0x00434D90: starts the network connection (DirtySDK::NetConnConnect)
    virtual void OnDeactivate(unsigned nextKey) // folded one-argument no-op
    {
    }
    virtual void vf0C(); // 0x00434DE0

    bool connected; // +0x10, set by OnActivate
};

typedef char FeslUnknown_00432DF0_size[sizeof(FeslUnknown_00432DF0) == 0x14 ? 1 : -1];

} // namespace Fesl
