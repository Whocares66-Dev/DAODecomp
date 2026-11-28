#pragma once
// NXU (the game's Collada exporter) node C_Accessor. Size 0x34: the allocation
// before its constructor 0x8CEBD0 pushes 52. Base C_Base (RTTI); vftable
// 0xB38E8C, 3 slots. Member offsets and types are the constructor's stores
// only: an attribute-name lookup result (call 0x008CBD80) is a const char*, an
// atoi result an int, fst/fstp a float, a byte store an unsigned char; dwords
// it only zeroes stay unsigned.
#include "NXU/C_Base.h"
#include <stddef.h>

namespace NXU
{
class C_Accessor : public C_Base
{
  public:
    virtual ~C_Accessor();
    virtual int GetKind();          // slot 1
    virtual void setText(int, int); // slot 2
    unsigned m18;                   // +0x18 ctor 0x8CEBD0
    unsigned m1C;                   // +0x1C ctor 0x8CEBD0
    unsigned m20;                   // +0x20 ctor 0x8CEBD0
    char pad_0024[0x4];             // +0x24 not stored by the constructor
    int m28;                        // +0x28 ctor 0x8CEBD0
    const char *m2C;                // +0x2C ctor 0x8CEBD0
    int m30;                        // +0x30 ctor 0x8CEBD0
};
typedef char C_Accessor_size[sizeof(C_Accessor) == 0x34 ? 1 : -1];
} // namespace NXU
