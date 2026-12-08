#pragma once
#include "Physics/JointPrototype.h"

namespace Physics
{
// vftable 0x00AFE0A8: scalar deleting destructor 0x005AF2B0, GetMemoryFootprint
// (inherited, 0x005AF290), CreateJoint 0x00833690, Clone 0x00836DD0.
class FixedJointPrototype : public JointPrototype
{
  public:
    FixedJointPrototype(const ECBase::ECString &name) : JointPrototype(name)
    {
    }
    FixedJointPrototype(); // 0x005AF270
    virtual ~FixedJointPrototype()
    {
    }
    virtual void GetMemoryFootprint(int *size, int *other);
    virtual Joint *CreateJoint(PhysicsActor *a, PhysicsActor *b); // 0x00833690
    virtual JointPrototype *Clone();                     // 0x00836DD0
};
} // namespace Physics
