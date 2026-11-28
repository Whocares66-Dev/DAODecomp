#pragma once
// NXU (the game's Collada exporter) node C_InstanceRigidBody. Size 0x38: the
// allocation before its constructor 0x8CCC40 pushes 56. Base C_Base (RTTI);
// vftable 0xB38DEC, 3 slots. Member offsets and types are the constructor's
// stores only: an attribute-name lookup result (call 0x008CBD80) is a const
// char*, an atoi result an int, fst/fstp a float, a byte store an unsigned
// char; dwords it only zeroes stay unsigned.
#include "NXU/C_Base.h"
#include <stddef.h>

namespace NXU
{
class C_InstanceRigidBody : public C_Base
{
  public:
    virtual ~C_InstanceRigidBody();
    virtual int GetKind();          // slot 1
    virtual void setText(int, int); // slot 2
    const char *m18;                // +0x18 ctor 0x8CCC40
    unsigned m1C;                   // +0x1C ctor 0x8CCC40
    float m20;                      // +0x20 ctor 0x8CCC40
    float m24;                      // +0x24 ctor 0x8CCC40
    float m28;                      // +0x28 ctor 0x8CCC40
    float m2C;                      // +0x2C ctor 0x8CCC40
    float m30;                      // +0x30 ctor 0x8CCC40
    float m34;                      // +0x34 ctor 0x8CCC40
};
typedef char C_InstanceRigidBody_size[sizeof(C_InstanceRigidBody) == 0x38 ? 1 : -1];
} // namespace NXU
