#include "Physics/DistanceJointPrototype.h"
#include "Physics/DistanceJoint.h"
#include "Physics/PhysicsActor.h"
#include "Physics/PhysicsScene.h"

namespace Physics
{

NxVec3 ToNxVec3(const float *value);

// FUNCTION: 0x00832840
DistanceJointPrototype::DistanceJointPrototype() : maxDistance(0.0f), minDistance(0.0f), spring(0.0f, 0.0f, 0.0f)
{
    flags = 0;
}

// FUNCTION: 0x00832880
void DistanceJointPrototype::GetMemoryFootprint(int *size, int *other)
{
    *size = sizeof(*this);
    *other = 0;
}

// FUNCTION: 0x008328A0 Physics::DistanceJointPrototype::`scalar deleting destructor'

// FUNCTION: 0x008328D0
DistanceJointPrototype::DistanceJointPrototype(const ECBase::ECString &name)
    : JointPrototype(name), spring(0.0f, 0.0f, 0.0f)
{
    maxDistance = 0.0f;
    flags = 0;
    minDistance = 0.0f;
}

// FUNCTION: 0x00833150
JointPrototype *DistanceJointPrototype::Clone()
{
    DistanceJointPrototype *dest = new DistanceJointPrototype(L"");
    CopyCommonFieldsTo(dest);
    dest->maxDistance = maxDistance;
    dest->minDistance = minDistance;
    dest->spring = spring;
    dest->flags = flags;
    return dest;
}

} // namespace Physics
