#include <intrin.h>
class GFxResource { public: virtual void ResourceVirtual(); int GNewOverrideBase; int field_0x8; int field_0xc; int field_0x10; GFxResource() : GNewOverrideBase(1), field_0x8(0), field_0xc(0x40000) { _ReadWriteBarrier(); } };
class GFxButtonCharacterDef : public GFxResource { public: virtual void ResourceVirtual(); int field_0x14; int field_0x18; int field_0x1c; int field_0x20; int field_0x24; int field_0x28; int field_0x2c; int field_0x30; GFxButtonCharacterDef(); };
// Initializes the button character definition and its resource base.
// FUNCTION: 0x00972210
GFxButtonCharacterDef::GFxButtonCharacterDef() : GFxResource(), field_0x14(0), field_0x18(0), field_0x1c(0), field_0x20(0), field_0x24(0), field_0x28(0), field_0x2c(0), field_0x30(0) {}


