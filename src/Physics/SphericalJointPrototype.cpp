// The original translation unit of the object 0x00830CF0..0x00830D50 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "Physics/SphericalJointPrototype.h"
#include "Physics/SphericalJoint.h"
#include "Physics/PhysicsActor.h"
#include "Physics/PhysicsScene.h"
#include <intrin.h>
#pragma hdrstop

namespace Physics
{
NxVec3 ToNxVec3(const float *value);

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

} // namespace Physics

#include "VC8StringOperations.h"
#include "Physics/JointPrototype.h"
#include "Physics/D6JointPrototype.h"
#include "Physics/D6Joint.h"
#include <xmmintrin.h>
#include "Graphics/IMemoryFootprint.h"
#include "ECBase/ECString.h"
#pragma intrinsic(_ReadWriteBarrier)

extern const float DAT_00B2740C;

namespace Physics
{
void *__cdecl ToNxQuat(void *out, void *in);

NxJointLimitSoftDesc ToNxJointLimitSoftDesc(const void *value);

NxJointDriveDesc ToNxJointDriveDesc(const void *value);

int ToNxD6JointMotion(int *motion);

} // namespace Physics

#include "Physics/RevoluteJointPrototype.h"
#include "Physics/RevoluteJoint.h"

namespace Physics
{
NxMotorDesc ToNxMotorDesc(const float *value);

}

#include "Physics/DistanceJointPrototype.h"
#include "Physics/DistanceJoint.h"

#include "Physics/PulleyJointPrototype.h"
#include "Physics/PulleyJoint.h"

namespace Physics
{
// FUNCTION: 0x00830CF0
unsigned int SphericalJointPrototype::GetFlags()
{
    return flags & 0x1f;
}

// FUNCTION: 0x00830D00
unsigned int D6JointPrototype::GetFlags()
{
    int flags = field_0x1C0;
    if (flags == 1)
        return 1;
    return ((flags != 2) - 1) & 2;
}

// FUNCTION: 0x00830D20
unsigned int RevoluteJointPrototype::GetFlags()
{
    return options.flags & 7;
}

// FUNCTION: 0x00830D30
unsigned int DistanceJointPrototype::GetFlags()
{
    return flags & 7;
}

// FUNCTION: 0x00830D40
unsigned int PulleyJointPrototype::GetFlags() const
{
    return flags & 3;
}
} // namespace Physics
