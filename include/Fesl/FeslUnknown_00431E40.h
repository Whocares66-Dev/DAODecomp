#pragma once
#include "Fesl/FeslUnknown_0041D430.h"

namespace Fesl
{
class FeslUnknown_00431710;

// Handler 13 in 0x00432E20: 0x18 bytes allocated at 0x004330C4, vftable 0x00AE4EF8. The scalar deleting
// destructor releases the record at +0x10.
class FeslUnknown_00431E40 : public FeslUnknown_0041D430
{
  public:
    virtual ~FeslUnknown_00431E40();                       // 0x00433490 (scalar deleting)
    virtual void OnActivate(int value);                    // 0x00436920
    virtual void OnDeactivate(unsigned nextKey);           // 0x00433D90
    virtual void vf44(const FeslUnknown_00431710 *source); // 0x004334E0
    virtual void vf4C();                                   // 0x00432C70
    virtual void vf50();                                   // 0x00431E40: enters state 12

    FeslUnknown_00431710 *record; // +0x10
    int unk14;
};

typedef char FeslUnknown_00431E40_size[sizeof(FeslUnknown_00431E40) == 0x18 ? 1 : -1];

} // namespace Fesl
