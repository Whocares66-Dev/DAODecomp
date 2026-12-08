#pragma once
#include "Physics/JointPrototype.h"

namespace Physics
{
struct CylindricalJointPrototype : public JointPrototype
{
  public:
    CylindricalJointPrototype();                                      // 0x00832C00
    explicit CylindricalJointPrototype(const ECBase::ECString &name); // 0x00832C50
    virtual ~CylindricalJointPrototype()
    {
    } // 0x00832C20 (scalar deleting destructor)
    virtual void GetMemoryFootprint(int *size, int *other);
    virtual Joint *CreateJoint(PhysicsActor *a, PhysicsActor *b); // 0x008348C0
    virtual JointPrototype *Clone();                     // 0x00832CD0
};
} // namespace Physics
