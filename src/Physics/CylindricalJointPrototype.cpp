// The original translation unit of the object 0x00832C00..0x00832CD0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "Physics/CylindricalJoint.h"
#include "Physics/CylindricalJointPrototype.h"
#include "Physics/PhysicsActor.h"
#include "Physics/PhysicsScene.h"

namespace Physics
{
NxVec3 __cdecl ToNxVec3(const float *v);

}

#include "Physics/SphericalJointPrototype.h"
#include "Physics/SphericalJoint.h"
#include <intrin.h>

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

#include "Physics/PulleyJointPrototype.h"
#include "Physics/PulleyJoint.h"

namespace Physics
{
NxMotorDesc ToNxMotorDesc(const float *value);

}

#include "VC8StringOperations.h"
#include "Physics/JointPrototype.h"
#include "Physics/D6JointPrototype.h"
#include "Physics/D6Joint.h"
#include <xmmintrin.h>
#include "Graphics/IMemoryFootprint.h"
#include "ECBase/ECString.h"
#include <limits>
#pragma intrinsic(_ReadWriteBarrier)

extern const float DAT_00B2740C;

namespace Physics
{
void *__cdecl ToNxQuat(void *out, void *in);

NxJointLimitSoftDesc ToNxJointLimitSoftDesc(const void *value);

NxJointDriveDesc ToNxJointDriveDesc(const void *value);

int ToNxD6JointMotion(int *motion);

// Startup-constructed empty string preceding Physics::s_infinity (0x00C39AB4; init 0x00AD3810, atexit 0x00AD8A70).
#pragma bss_seg(push, ".bss$jp")

static ECBase::ECString s_physicsDefaultName;

#pragma bss_seg(pop)

static const float s_infinity = std::numeric_limits<float>::infinity();

// Called after the drive members and position have been constructed, before
// orientation. The two constructors schedule the zero stores differently.
__forceinline void D6JointPrototype::InitializeDrives(D6JointPrototype *__restrict p, bool named)
{
    static_cast<volatile float &>(p->xDrive.spring) = 0.0f;
    static_cast<volatile float &>(p->xDrive.damping) = 0.0f;
    p->xDrive.type = 0;
    p->xDrive.forceLimit = s_infinity;
    p->yDrive.type = 0;
    static_cast<volatile float &>(p->yDrive.spring) = 0.0f;
    static_cast<volatile float &>(p->yDrive.damping) = 0.0f;
    p->yDrive.forceLimit = s_infinity;
    p->zDrive.type = 0;
    static_cast<volatile float &>(p->zDrive.spring) = 0.0f;
    static_cast<volatile float &>(p->zDrive.damping) = 0.0f;
    p->zDrive.forceLimit = s_infinity;
    p->swingDrive.type = 0;
    static_cast<volatile float &>(p->swingDrive.spring) = 0.0f;
    static_cast<volatile float &>(p->swingDrive.damping) = 0.0f;
    p->swingDrive.forceLimit = s_infinity;
    if (named)
    {
        p->twistDrive.type = 0;
        p->twistDrive.spring = 0.0f;
        p->twistDrive.damping = 0.0f;
    }
    else
    {
        p->twistDrive.type = 0;
        static_cast<volatile float &>(p->twistDrive.spring) = 0.0f;
        static_cast<volatile float &>(p->twistDrive.damping) = 0.0f;
    }
    p->twistDrive.forceLimit = s_infinity;
    p->slerpDrive.type = 0;
    if (named)
    {
        p->slerpDrive.spring = 0.0f;
        p->slerpDrive.damping = 0.0f;
    }
    else
    {
        static_cast<volatile float &>(p->slerpDrive.spring) = 0.0f;
        static_cast<volatile float &>(p->slerpDrive.damping) = 0.0f;
    }
    p->slerpDrive.forceLimit = s_infinity;
    static_cast<volatile float &>(p->drivePosition.x) = 0.0f;
    static_cast<volatile float &>(p->drivePosition.y) = 0.0f;
    static_cast<volatile float &>(p->drivePosition.z) = 0.0f;
}

} // namespace Physics

namespace Physics
{
// FUNCTION: 0x00832C00
CylindricalJointPrototype::CylindricalJointPrototype()
{
}

// FUNCTION: 0x00832C20 Physics::CylindricalJointPrototype::`scalar deleting destructor'

// FUNCTION: 0x00832C50
CylindricalJointPrototype::CylindricalJointPrototype(const ECBase::ECString &name) : JointPrototype(name)
{
}

// From src/Physics/0x00832C70_Physics_JointPrototype_CopyCommonFieldsTo.cpp
// FUNCTION: 0x00832C70
void JointPrototype::CopyCommonFieldsTo(void *dest)
{
    char *s = (char *)this;
    char *d = (char *)dest;
    *(__m128 *)(d + 0x10) = *(__m128 *)(s + 0x10);
    *(__m128 *)(d + 0x20) = *(__m128 *)(s + 0x20);
    *(__m128 *)(d + 0x30) = *(__m128 *)(s + 0x30);
    *(__m128 *)(d + 0x40) = *(__m128 *)(s + 0x40);
    *(__m128 *)(d + 0x50) = *(__m128 *)(s + 0x50);
    *(__m128 *)(d + 0x60) = *(__m128 *)(s + 0x60);
    *(float *)(d + 0x70) = *(float *)(s + 0x70);
    *(float *)(d + 0x74) = *(float *)(s + 0x74);
    *(unsigned char *)(d + 0x78) = *(unsigned char *)(s + 0x78);
    ((ECBase::ECString *)(d + 0x7c))->operator=(*(ECBase::ECString *)(s + 0x7c));
}
} // namespace Physics
