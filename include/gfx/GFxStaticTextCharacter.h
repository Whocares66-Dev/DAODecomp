#ifndef INC_GFXSTATICTEXTCHARACTER_H
#define INC_GFXSTATICTEXTCHARACTER_H

#include "GFxCharacter.h"

// GFxStaticTextCharacter: RTTI bases GFxGenericCharacter -> GFxCharacter (COL 0x00B881CC). Size 0x164: operator new
// (push 0x164) at 0x00943D1B before the constructor 0x00943490. vftables: +0x00 0x00B4BF2C, +0x10 0x00B4BF1C (the
// constructor stores both after the GFxGenericCharacter constructor 0x0097BE70). It adds no virtual slots over
// GFxCharacter's. The constructor builds two sub-objects in place; what lies between them is not identified.
class GFxStaticTextCharacter : public GFxGenericCharacter
{
public:
    UInt8 pad_0070[0xD0];   // +0x70 sub-object constructed by 0x009B28A0 (its +0x78 dword and +0x7C word are zeroed there)
    UInt8 pad_0140[0x24];   // +0x140 GRefCountBase-derived object: ctor 0x009432D0 (base ctor 0x00418F90, vftable 0x00B4BE98)
};

typedef char GFxStaticTextCharacter_size[sizeof(GFxStaticTextCharacter) == 0x164 ? 1 : -1];

#endif
