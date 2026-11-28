#pragma once
// NXU (the game's Collada exporter) node C_PhysicsScene. Size 0x38: the
// allocation before its constructor 0x8CFA80 pushes 56. Base C_Base (RTTI);
// vftable 0xB38F40, 3 slots. Member offsets and types are the constructor's
// stores only: an attribute-name lookup result (call 0x008CBD80) is a const
// char*, an atoi result an int, fst/fstp a float, a byte store an unsigned
// char; dwords it only zeroes stay unsigned.
#include "NXU/C_Base.h"
#include <stddef.h>

namespace NXU
{
class C_PhysicsScene : public C_Base
{
  public:
    virtual ~C_PhysicsScene();
    virtual int GetKind();          // slot 1
    virtual void setText(int, int); // slot 2
    float m18;                      // +0x18 ctor 0x8CFA80
    float m1C;                      // +0x1C ctor 0x8CFA80
    float m20;                      // +0x20 ctor 0x8CFA80
    float m24;                      // +0x24 ctor 0x8CFA80
    unsigned m28;                   // +0x28 ctor 0x8CFA80
    unsigned m2C;                   // +0x2C ctor 0x8CFA80
    unsigned m30;                   // +0x30 ctor 0x8CFA80
    char pad_0034[0x4];             // +0x34 to the proven end
};
typedef char C_PhysicsScene_size[sizeof(C_PhysicsScene) == 0x38 ? 1 : -1];
} // namespace NXU
