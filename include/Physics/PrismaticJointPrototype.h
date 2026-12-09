#pragma once
#include "Physics/JointPrototype.h"

namespace Physics
{
class PrismaticJointPrototype : public JointPrototype
{
  public:
    PrismaticJointPrototype(); // 0x005AF380
    PrismaticJointPrototype(const ECBase::ECString &name);
    virtual ~PrismaticJointPrototype()
    {
    }
    virtual void GetMemoryFootprint(int *size, int *other);
    virtual Joint *CreateJoint(PhysicsActor *a, PhysicsActor *b); // 0x00835960
    virtual JointPrototype *Clone();                     // 0x00836FE0
};
} // namespace Physics
