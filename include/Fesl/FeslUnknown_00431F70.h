#pragma once
#include "Fesl/FeslUnknown_0041D430.h"

namespace Fesl
{

// Handler 4 in 0x00432E20: 0x14 bytes, vftable 0x00AE5110 (scalar deleting destructor 0x00432DF0, folded with
// handler 3's).
class FeslUnknown_00431F70 : public FeslUnknown_0041D430
{
  public:
    virtual void OnActivate(int arg); // 0x00431F70: connects the network unless already in state 5, enters state 5
    virtual void OnDeactivate(unsigned nextKey)
    {
    }

    int unk10;
};

typedef char FeslUnknown_00431F70_size[sizeof(FeslUnknown_00431F70) == 0x14 ? 1 : -1];

} // namespace Fesl
