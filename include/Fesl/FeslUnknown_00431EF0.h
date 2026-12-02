#pragma once
#include "Fesl/FeslUnknown_0041D430.h"

namespace Fesl
{

// Handler 18 (the error state) in 0x00432E20: 0x28 bytes allocated at 0x004331B8, vftable 0x00AE5280 (scalar
// deleting destructor 0x00432D50, vf0C 0x004335D0, vf14 0x00431EF0, vf18 0x00431F00).
class FeslUnknown_00431EF0 : public FeslUnknown_0041D430
{
  public:
    // The OnActivate argument: 0x00433B10 and 0x00432B80 build one (type 0) and pass it with key 0x12.
    struct Activation
    {
        int type; // 0
        int unk04;
        int unk08;
        int unk0C;
        char unk10;
    };

    virtual void OnActivate(int value); // 0x00432D80: keeps a copy of the activation (or a cleared one)

    Activation activation; // +0x10
    bool active;           // +0x24
};

typedef char FeslUnknown_00431EF0_size[sizeof(FeslUnknown_00431EF0) == 0x28 ? 1 : -1];

} // namespace Fesl
