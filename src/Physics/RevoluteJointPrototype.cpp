#include "Physics/RevoluteJointPrototype.h"
#include "Physics/RevoluteJoint.h"
#include "Physics/PhysicsActor.h"
#include "Physics/PhysicsScene.h"

namespace Physics
{

NxVec3 ToNxVec3(const float *value);
NxJointLimitDesc ToNxJointLimitDesc(const float *value);
NxMotorDesc ToNxMotorDesc(const float *value);
int ToNxJointProjectionMode(int *mode);

// FUNCTION: 0x00832370
RevoluteJointPrototype::RevoluteJointPrototype() : spring(0.0f, 0.0f, 0.0f)
{
    projectionDistance = 1.0f;
    projectionAngle = 0.0872f;
}

// Folded with ShapePrototype::GetMemoryFootprint at 0x008323E0.
void RevoluteJointPrototype::GetMemoryFootprint(int *size, int *other)
{
    *size = sizeof(*this);
    *other = 0;
}

// FUNCTION: 0x00832400 Physics::RevoluteJointPrototype::`scalar deleting destructor'

// FUNCTION: 0x00832430
RevoluteJointPrototype::RevoluteJointPrototype(const ECBase::ECString &name)
    : JointPrototype(name), spring(0.0f, 0.0f, 0.0f)
{
    projectionDistance = 1.0f;
    projectionAngle = 0.0872f;
}

// FUNCTION: 0x00833370
RevoluteJointPrototype *RevoluteJointPrototype::Clone()
{
    RevoluteJointPrototype *result = new RevoluteJointPrototype(L"");
    CopyCommonFieldsTo(result);
    result->lowLimit = lowLimit;
    result->highLimit = highLimit;
    result->motor = motor;
    result->spring = spring;
    result->projectionDistance = projectionDistance;
    result->projectionAngle = projectionAngle;
    result->options = options;
    return result;
}

} // namespace Physics
