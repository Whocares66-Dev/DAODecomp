#pragma once
// NXU (the game's Collada exporter) node C_FloatArray. Size 0x24: the
// allocation before its constructor 0x8CC650 pushes 36. Base C_Base (RTTI);
// vftable 0xB38D24, 4 slots. Member offsets and types are the constructor's
// stores only: an attribute-name lookup result (call 0x008CBD80) is a const
// char*, an atoi result an int, fst/fstp a float, a byte store an unsigned
// char; dwords it only zeroes stay unsigned.
#include "NXU/C_Base.h"
#include <stddef.h>

namespace NXU
{
class C_FloatArray : public C_Base
{
  public:
    virtual ~C_FloatArray();
    virtual int GetKind();          // slot 1
    virtual void setText(int, int); // slot 2
    virtual int vf0C();             // slot 3
    const char *m18;                // +0x18 ctor 0x8CC650
    const char *m1C;                // +0x1C ctor 0x8CC650
    unsigned m20;                   // +0x20 ctor 0x8CC650
};
typedef char C_FloatArray_size[sizeof(C_FloatArray) == 0x24 ? 1 : -1];
} // namespace NXU
