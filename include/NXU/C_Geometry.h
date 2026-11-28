#pragma once
// NXU (the game's Collada exporter) node C_Geometry. Size 0x2C: the allocation
// before its constructor 0x8CF1A0 pushes 44. Base C_Base (RTTI); vftable
// 0xB38EE8, 3 slots. Member offsets and types are the constructor's stores
// only: an attribute-name lookup result (call 0x008CBD80) is a const char*, an
// atoi result an int, fst/fstp a float, a byte store an unsigned char; dwords
// it only zeroes stay unsigned.
#include "NXU/C_Base.h"
#include <stddef.h>

namespace NXU
{
class C_Geometry : public C_Base
{
  public:
    virtual ~C_Geometry();
    virtual int GetKind();          // slot 1
    virtual void setText(int, int); // slot 2
    unsigned m18;                   // +0x18 ctor 0x8CF1A0
    unsigned m1C;                   // +0x1C ctor 0x8CF1A0
    unsigned m20;                   // +0x20 ctor 0x8CF1A0
    unsigned m24;                   // +0x24 ctor 0x8CF1A0
    char pad_0028[0x4];             // +0x28 to the proven end
};
typedef char C_Geometry_size[sizeof(C_Geometry) == 0x2C ? 1 : -1];
} // namespace NXU
