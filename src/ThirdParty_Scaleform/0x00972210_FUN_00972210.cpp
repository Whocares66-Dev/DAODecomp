#include "GFxResource.h"

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

class __declspec(novtable) GFxCharacterDef : public GFxResource {
public:
    int field_0xc;
    int field_0x10;
    GFxCharacterDef() : field_0xc(0x40000) { _ReadWriteBarrier(); }
};
class GFxButtonCharacterDef : public GFxCharacterDef { public: virtual ~GFxButtonCharacterDef(); virtual UInt GetResourceTypeCode() const; int field_0x14; int field_0x18; int field_0x1c; int field_0x20; int field_0x24; int field_0x28; int field_0x2c; int field_0x30; GFxButtonCharacterDef(); };
// Initializes the button character definition and its resource base.
// FUNCTION: 0x00972210
GFxButtonCharacterDef::GFxButtonCharacterDef() : GFxCharacterDef(), field_0x14(0), field_0x18(0), field_0x1c(0), field_0x20(0), field_0x24(0), field_0x28(0), field_0x2c(0), field_0x30(0) {}

