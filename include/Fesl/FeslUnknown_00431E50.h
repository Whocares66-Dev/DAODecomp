#pragma once
#include "Fesl/FeslUnknown_0041D430.h"
#include "Fesl/FeslUnknown_004235B0.h"

namespace Fesl
{

// Handler 14 in 0x00432E20: 0x18 bytes allocated at 0x004330F5, vftable 0x00AE4F58 (scalar deleting destructor
// 0x00432CA0, OnActivate 0x00431E50). The second base at +0x10 (0x00AE1A8C, then 0x00AE4F50: [0x00432050 = this-0x10
// thunk to the SDD, 0x00434AF0]) is the listener OnActivate registers with the transactor's +0x33C0 notifier; the
// SDD restores 0x00AE1A8C there.
class FeslUnknown_00431E50 : public FeslUnknown_0041D430, public FeslUnknown_004235B0Listener
{
  public:
    virtual void OnActivate(int arg); // 0x00431E50
    virtual void OnDeactivate(unsigned nextKey)
    {
    }
    virtual void vf0C();                                          // 0x00431EA0: enters state 15 when pending is set
    virtual void OnValueChanged(int value, int context, int arg); // 0x00434AF0 (slot 1 of 0x00AE4F50)

    bool pending; // +0x14
};

typedef char FeslUnknown_00431E50_size[sizeof(FeslUnknown_00431E50) == 0x18 ? 1 : -1];

} // namespace Fesl
