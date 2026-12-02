#pragma once
#include "Fesl/FeslUnknown_0041D430.h"

namespace Fesl
{

// Handler 1 in 0x00432E20: 0x10 bytes, vftable 0x00AE4C90 (scalar deleting destructor 0x004322C0, shared).
class FeslUnknown_00431C80 : public FeslUnknown_0041D430
{
  public:
    // 0x00431C80: resets the title's registration list, then enters state 3 with arg.
    virtual void OnActivate(int arg);
};

typedef char FeslUnknown_00431C80_size[sizeof(FeslUnknown_00431C80) == 0x10 ? 1 : -1];

} // namespace Fesl
