#pragma once
// NXU (the game's Collada exporter) node C_Triangles. Size 0x50: the allocation
// before its constructor 0x8CEE70 pushes 80. Base C_Base (RTTI); vftable
// 0xB38EB8, 3 slots. Member offsets and types are the constructor's stores
// only: an attribute-name lookup result (call 0x008CBD80) is a const char*, an
// atoi result an int, fst/fstp a float, a byte store an unsigned char; dwords
// it only zeroes stay unsigned.
#include "NXU/C_Base.h"
#include <stddef.h>

namespace NXU
{
class C_Triangles : public C_Base
{
  public:
    virtual ~C_Triangles();
    virtual int GetKind();          // slot 1
    virtual void setText(int, int); // slot 2
    unsigned m18;                   // +0x18 ctor 0x8CEE70
    unsigned m1C;                   // +0x1C ctor 0x8CEE70
    unsigned m20;                   // +0x20 ctor 0x8CEE70
    unsigned m24;                   // +0x24 ctor 0x8CEE70
    char pad_0028[0x4];             // +0x28 not stored by the constructor
    const char *m2C;                // +0x2C ctor 0x8CEE70
    unsigned m30;                   // +0x30 ctor 0x8CEE70
    unsigned m34;                   // +0x34 ctor 0x8CEE70
    unsigned m38;                   // +0x38 ctor 0x8CEE70
    char pad_003C[0x4];             // +0x3C not stored by the constructor
    unsigned m40;                   // +0x40 ctor 0x8CEE70
    unsigned m44;                   // +0x44 ctor 0x8CEE70
    unsigned m48;                   // +0x48 ctor 0x8CEE70
    char pad_004C[0x4];             // +0x4C to the proven end
};
typedef char C_Triangles_size[sizeof(C_Triangles) == 0x50 ? 1 : -1];
} // namespace NXU
