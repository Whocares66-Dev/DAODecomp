#pragma once
// NXU (the game's Collada exporter) node C_Mesh. Size 0x44: the allocation
// before its constructor 0x8CEFF0 pushes 68. Base C_Base (RTTI); vftable
// 0xB38ED8, 3 slots. Member offsets and types are the constructor's stores
// only: an attribute-name lookup result (call 0x008CBD80) is a const char*, an
// atoi result an int, fst/fstp a float, a byte store an unsigned char; dwords
// it only zeroes stay unsigned.
#include "NXU/C_Base.h"
#include <stddef.h>

namespace NXU
{
class C_Mesh : public C_Base
{
  public:
    virtual ~C_Mesh();
    virtual int GetKind();          // slot 1
    virtual void setText(int, int); // slot 2
    const char *m18;                // +0x18 ctor 0x8CEFF0
    unsigned char m1C;              // +0x1C ctor 0x8CEFF0
    char pad_001D[0x3];             // +0x1D not stored by the constructor
    unsigned m20;                   // +0x20 ctor 0x8CEFF0
    unsigned m24;                   // +0x24 ctor 0x8CEFF0
    unsigned m28;                   // +0x28 ctor 0x8CEFF0
    char pad_002C[0x4];             // +0x2C not stored by the constructor
    unsigned m30;                   // +0x30 ctor 0x8CEFF0
    unsigned m34;                   // +0x34 ctor 0x8CEFF0
    unsigned m38;                   // +0x38 ctor 0x8CEFF0
    unsigned m3C;                   // +0x3C ctor 0x8CEFF0
    char pad_0040[0x4];             // +0x40 to the proven end
};
typedef char C_Mesh_size[sizeof(C_Mesh) == 0x44 ? 1 : -1];
} // namespace NXU
