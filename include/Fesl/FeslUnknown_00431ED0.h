#pragma once
#include "Fesl/FeslUnknown_0041D430.h"

namespace Fesl
{

// Handler 16 in 0x00432E20: 0x18 bytes, vftable 0x00AE5060 (scalar deleting destructor 0x00432CE0).
class FeslUnknown_00431ED0 : public FeslUnknown_0041D430
{
  public:
    virtual void OnActivate(int value); // 0x00432D10: enters dispatcher state 3, keeps the activation's +4 word
    virtual void OnDeactivate(unsigned nextKey)
    {
    }
    virtual void vf0C(); // 0x004335A0: tells the listeners once (OnAuthNotReady)
    virtual void vf1C(); // 0x00431ED0: flags the dispatcher (+0x12A) and enters state 7

    int unk10;    // +0x10, from the activation argument
    bool pending; // +0x14, set by OnActivate, cleared by vf0C
};

typedef char FeslUnknown_00431ED0_size[sizeof(FeslUnknown_00431ED0) == 0x18 ? 1 : -1];

} // namespace Fesl
