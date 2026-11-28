#pragma once
// NXU (the game's Collada exporter) node C_PhysicsModel. Size 0x48: the
// allocation before its constructor 0x8CF730 pushes 72. Base C_Base (RTTI);
// vftable 0xB38F08, 3 slots. Member offsets and types are the constructor's
// stores only: an attribute-name lookup result (call 0x008CBD80) is a const
// char*, an atoi result an int, fst/fstp a float, a byte store an unsigned
// char; dwords it only zeroes stay unsigned.
#include "NXU/C_Base.h"
#include <stddef.h>

namespace NXU
{
class C_PhysicsModel : public C_Base
{
  public:
    virtual ~C_PhysicsModel();
    virtual int GetKind();          // slot 1
    virtual void setText(int, int); // slot 2
    unsigned m18;                   // +0x18 ctor 0x8CF730
    unsigned m1C;                   // +0x1C ctor 0x8CF730
    unsigned m20;                   // +0x20 ctor 0x8CF730
    char pad_0024[0x4];             // +0x24 not stored by the constructor
    unsigned m28;                   // +0x28 ctor 0x8CF730
    unsigned m2C;                   // +0x2C ctor 0x8CF730
    unsigned m30;                   // +0x30 ctor 0x8CF730
    char pad_0034[0x4];             // +0x34 not stored by the constructor
    unsigned m38;                   // +0x38 ctor 0x8CF730
    unsigned m3C;                   // +0x3C ctor 0x8CF730
    unsigned m40;                   // +0x40 ctor 0x8CF730
    char pad_0044[0x4];             // +0x44 to the proven end
};
typedef char C_PhysicsModel_size[sizeof(C_PhysicsModel) == 0x48 ? 1 : -1];
} // namespace NXU
