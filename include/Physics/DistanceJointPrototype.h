#pragma once
#include "Math/Vector3.h"
#include "Physics/JointPrototype.h"

namespace Physics
{
struct DistanceJointPrototype : public JointPrototype
{
  public:
    DistanceJointPrototype();                             // 0x00832840
    DistanceJointPrototype(const ECBase::ECString &name); // 0x008328D0
    virtual ~DistanceJointPrototype()
    {
    } // 0x008328A0 (scalar deleting destructor)
    virtual void GetMemoryFootprint(int *size, int *other) // 0x00832880
    {
        *size = sizeof(*this);
        *other = 0;
    }
    virtual Joint *CreateJoint(PhysicsActor *a, PhysicsActor *b); // 0x00834CA0
    virtual JointPrototype *Clone();                     // 0x00833150
    unsigned int GetFlags();                             // 0x00830D30

  public:
    float maxDistance;
    float minDistance;
    Vector3 spring;
    unsigned int flags;
};
} // namespace Physics
