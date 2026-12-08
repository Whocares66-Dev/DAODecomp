#pragma once
#include "Physics/JointPrototype.h"

namespace Physics
{
// vftable 0x00AFE0D0: scalar deleting destructor 0x005AF350, GetMemoryFootprint
// (inherited, 0x005AF290), CreateJoint 0x00835580, Clone 0x00836F30.
class PointOnLineJointPrototype : public JointPrototype
{
  public:
    PointOnLineJointPrototype(const ECBase::ECString &name) : JointPrototype(name)
    {
    }
    PointOnLineJointPrototype(); // 0x005AF330
    virtual ~PointOnLineJointPrototype()
    {
    }
    virtual void GetMemoryFootprint(int *size, int *other);
    virtual Joint *CreateJoint(PhysicsActor *a, PhysicsActor *b); // 0x00835580
    virtual JointPrototype *Clone();                     // 0x00836F30
};
} // namespace Physics
