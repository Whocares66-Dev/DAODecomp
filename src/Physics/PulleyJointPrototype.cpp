// The original translation unit of the object 0x00832920..0x00832C00 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "Physics/PulleyJointPrototype.h"
#include "Physics/PulleyJoint.h"
#include "Physics/PhysicsActor.h"
#include "Physics/PhysicsScene.h"

namespace Physics
{
NxVec3 ToNxVec3(const float *value);

NxMotorDesc ToNxMotorDesc(const float *value);

} // namespace Physics

#include "Physics/SphericalJointPrototype.h"
#include "Physics/SphericalJoint.h"
#include <intrin.h>

namespace Physics
{
NxJointLimitDesc ToNxJointLimitDesc(const float *value);

int ToNxJointProjectionMode(int *mode);

__forceinline SphericalJointPrototype::Limit::Limit()
{
}

__forceinline SphericalJointPrototype::Limit::Limit(float value, float restitution, float hardness)
    : value(value), restitution(restitution), hardness(hardness)
{
}

__forceinline SphericalJointPrototype::TwistSettings::TwistSettings() : projectionDistance(0.01f)
{
    low.value = 0.0f;
    low.restitution = 0.0f;
    high.value = 0.0f;
    high.restitution = 0.0f;
    low.hardness = 1.0f;
    high.hardness = 1.0f;
}

__forceinline SphericalJointPrototype::TwistSettings::TwistSettings(float distance) : projectionDistance(distance)
{
    low.hardness = 1.0f;
    high.hardness = 1.0f;
    low.value = 0.0f;
    low.restitution = 0.0f;
    high.value = 0.0f;
    high.restitution = 0.0f;
}

__forceinline SphericalJointPrototype::Springs::Springs()
{
    twist.spring = 0.0f;
    twist.damper = 0.0f;
    twist.targetValue = 0.0f;
    swing.spring = 0.0f;
    swing.damper = 0.0f;
    swing.targetValue = 0.0f;
    joint.spring = 0.0f;
    joint.damper = 0.0f;
    joint.targetValue = 0.0f;
}

// The executable folds this override with ShapePrototype::GetMemoryFootprint at
// 0x008323E0.
void PulleyJointPrototype::GetMemoryFootprint(int *size, int *other)
{
    *size = sizeof(*this);
    *other = 0;
}

// FUNCTION: 0x00832920
PulleyJointPrototype::PulleyJointPrototype()
{
    distance = 0.0f;
    flags = 0;
    stiffness = 1.0f;
    ratio = 1.0f;
}

// FUNCTION: 0x00832980 Physics::PulleyJointPrototype::`scalar deleting destructor'

// FUNCTION: 0x008329B0
PulleyJointPrototype::PulleyJointPrototype(const ECBase::ECString &name) : JointPrototype(name)
{
    distance = 0.0f;
    flags = 0;
    stiffness = 1.0f;
    ratio = 1.0f;
}

// FUNCTION: 0x00832A10
SphericalJointPrototype::SphericalJointPrototype() : swingAxis(0.0f, 0.0f, 1.0f), swingLimit(0.0f, 0.0f, 1.0f)
{
    flags = 0;
    projectionMode = 0;
}

// FUNCTION: 0x00832AD0
void SphericalJointPrototype::GetMemoryFootprint(int *size, int *extra)
{
    *size = sizeof(*this);
    *extra = 0;
}

// FUNCTION: 0x00832AF0 Physics::SphericalJointPrototype::`scalar deleting destructor'

// FUNCTION: 0x00832B20
SphericalJointPrototype::SphericalJointPrototype(const ECBase::ECString &name)
    : JointPrototype(name), twist(1.0f), swingLimit(0.0f, 0.0f, 1.0f)
{
    flags = 0;
    swingAxis = JointVec3(0.0f, 0.0f, 1.0f);
    _ReadWriteBarrier();
    projectionMode = 0;
}
} // namespace Physics
