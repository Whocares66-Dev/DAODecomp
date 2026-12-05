// The original translation unit of the object 0x00831F90..0x00833670 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "Physics/D6Joint.h"
#pragma hdrstop

void __cdecl operator delete(void *) throw();

// From src/Physics/0x00831FC0_Physics_D6Joint_scalardeletingdestructor.cpp

#include "Physics/DistanceJoint.h"
#include "Physics/FixedJoint.h"
#include "Physics/PointInPlaneJoint.h"
#include "Physics/PointOnLineJoint.h"
#include "Physics/PrismaticJoint.h"
#include "Physics/PulleyJoint.h"
#include "Physics/SphericalJoint.h"

#include "VC8StringOperations.h"
#include "Physics/JointPrototype.h"
#include "Physics/D6JointPrototype.h"
#include "Physics/PhysicsActor.h"
#include "Physics/PhysicsScene.h"
#include <xmmintrin.h>
#include <intrin.h>
#include "Graphics/IMemoryFootprint.h"
#include "ECBase/ECString.h"
#include <limits>
#pragma intrinsic(_ReadWriteBarrier)

extern const float DAT_00B2740C;

namespace Physics
{
NxVec3 ToNxVec3(const float *value);

void *__cdecl ToNxQuat(void *out, void *in);

NxJointLimitSoftDesc ToNxJointLimitSoftDesc(const void *value);

NxJointDriveDesc ToNxJointDriveDesc(const void *value);

int ToNxD6JointMotion(int *motion);

int ToNxJointProjectionMode(int *mode);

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

#include "Physics/CylindricalJoint.h"
#include "Physics/CylindricalJointPrototype.h"

namespace Physics
{
NxVec3 __cdecl ToNxVec3(const float *v);

}

// The executable folds this override into JointPrototype::GetMemoryFootprint.
void Physics::CylindricalJointPrototype::GetMemoryFootprint(int *size, int *other)
{
    *size = sizeof(*this);
    *other = 0;
}

#include "Physics/SphericalJointPrototype.h"

namespace Physics
{
NxJointLimitDesc ToNxJointLimitDesc(const float *value);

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

namespace Physics
{
NxMotorDesc ToNxMotorDesc(const float *value);

}

#include "Physics/RevoluteJointPrototype.h"
#include "Physics/RevoluteJoint.h"
#include "Physics/ShapePrototype.h"

__forceinline void CopyMatrix(Math::Matrix4x4f *d, const Math::Matrix4x4f *s)
{
    d->row[0] = s->row[0];
    d->row[1] = s->row[1];
    d->row[2] = s->row[2];
    d->row[3] = s->row[3];
}

#include "Physics/DistanceJointPrototype.h"

namespace Physics
{
// The executable folds this override with ShapePrototype::GetMemoryFootprint at
// 0x008323E0.
void PulleyJointPrototype::GetMemoryFootprint(int *size, int *other)
{
    *size = sizeof(*this);
    *other = 0;
}

// FUNCTION: 0x00831FC0
D6Joint *D6Joint::ScalarDelete(unsigned char flags)
{
    this->D6Joint::~D6Joint();
    if (flags & 1)
        operator delete(this);
    return this;
}

// FUNCTION: 0x00831FF0
DistanceJoint *DistanceJoint::ScalarDelete(unsigned char flags)
{
    this->DistanceJoint::~DistanceJoint();
    if (flags & 1)
        operator delete(this);
    return this;
}

// FUNCTION: 0x00832020
FixedJoint *FixedJoint::ScalarDelete(unsigned char flags)
{
    this->FixedJoint::~FixedJoint();
    if (flags & 1)
        operator delete(this);
    return this;
}

// FUNCTION: 0x00832050
PointInPlaneJoint *PointInPlaneJoint::ScalarDelete(unsigned char flags)
{
    this->PointInPlaneJoint::~PointInPlaneJoint();
    if (flags & 1)
        operator delete(this);
    return this;
}

// FUNCTION: 0x00832080
PointOnLineJoint *PointOnLineJoint::ScalarDelete(unsigned char flags)
{
    this->PointOnLineJoint::~PointOnLineJoint();
    if (flags & 1)
        operator delete(this);
    return this;
}

} // namespace Physics

// From
// src/Physics/0x008320B0_Physics_PrismaticJoint_scalardeletingdestructor.cpp
// FUNCTION: 0x008320B0
Physics::PrismaticJoint *Physics::PrismaticJoint::ScalarDelete(unsigned char flags)
{
    this->PrismaticJoint::~PrismaticJoint();
    if (flags & 1)
        operator delete(this);
    return this;
}

// From src/Physics/0x008320E0_Physics_PulleyJoint_scalardeletingdestructor.cpp
// FUNCTION: 0x008320E0
Physics::PulleyJoint *Physics::PulleyJoint::ScalarDelete(unsigned char flags)
{
    this->PulleyJoint::~PulleyJoint();
    if (flags & 1)
        operator delete(this);
    return this;
}

namespace Physics
{
// FUNCTION: 0x00832140
SphericalJoint *SphericalJoint::ScalarDelete(unsigned char flags)
{
    this->SphericalJoint::~SphericalJoint();
    if (flags & 1)
        operator delete(this);
    return this;
}

// FUNCTION: 0x00832170
JointPrototype::JointPrototype() : maxForce(s_infinity), maxTorque(s_infinity), collisionEnabled(true)
{
    localAxisA = localAxisB = JointVec3(1.0f, 0.0f, 0.0f);
    localNormalA = localNormalB = JointVec3(0.0f, 0.0f, 1.0f);
    localAnchorA = localAnchorB = JointVec3(0.0f, 0.0f, 0.0f);
}

// FUNCTION: 0x00832270
JointPrototype::JointPrototype(const ECBase::ECString &n)
    : maxForce(s_infinity), maxTorque(s_infinity), collisionEnabled(true), name(n)
{
    localAxisA = localAxisB = JointVec3(1.0f, 0.0f, 0.0f);
    localNormalA = localNormalB = JointVec3(0.0f, 0.0f, 1.0f);
    localAnchorA = localAnchorB = JointVec3(0.0f, 0.0f, 0.0f);
}

// FUNCTION: 0x00832370
RevoluteJointPrototype::RevoluteJointPrototype() : spring(0.0f, 0.0f, 0.0f)
{
    projectionDistance = 1.0f;
    projectionAngle = 0.0872f;
}

} // namespace Physics

// From src/Physics/0x008323E0_Physics_ShapePrototype_GetMemoryFootprint.cpp
// FUNCTION: 0x008323E0
void Physics::ShapePrototype::GetMemoryFootprint(int *size, int *other)
{
    *size = 0xe0;
    *other = 0;
}

namespace Physics
{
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

// FUNCTION: 0x008324B0
D6JointPrototype::D6JointPrototype()
    : xMotion(2), yMotion(2), zMotion(2), swing1Motion(2), swing2Motion(2), twistMotion(2),
      driveOrientation((InitializeDrives(this, false), true))
{
    static_cast<volatile int &>(projectionMode) = 0;
    static_cast<volatile float &>(projectionDistance) = 0.1f;
    static_cast<volatile int &>(field_0x1C0) = -1;
    static_cast<volatile float &>(projectionAngle) = DAT_00B2740C;
    static_cast<volatile float &>(gearRatio) = 1.0f;
}

// FUNCTION: 0x00832650
void D6JointPrototype::GetMemoryFootprint(int *size, int *other)
{
    *size = sizeof(*this);
    *other = 0;
}

// Emitted by VC8 with the vftable.
// FUNCTION: 0x00832670 Physics::D6JointPrototype::`scalar deleting destructor'

// FUNCTION: 0x008326A0
D6JointPrototype::D6JointPrototype(const ECBase::ECString &name)
    : JointPrototype(name), driveOrientation((InitializeDrives(this, true), true))
{
    static_cast<volatile int &>(xMotion) = 2;
    static_cast<volatile float &>(projectionDistance) = 0.1f;
    static_cast<volatile int &>(yMotion) = 2;
    double limit = DAT_00B2740C;
    static_cast<volatile int &>(zMotion) = 2;
    static_cast<volatile float &>(projectionAngle) = static_cast<float>(limit);
    static_cast<volatile int &>(swing1Motion) = 2;
    _ReadWriteBarrier();
    static_cast<volatile int &>(swing2Motion) = 2;
    static_cast<volatile int &>(twistMotion) = 2;
    static_cast<volatile float &>(gearRatio) = 1.0f;
    static_cast<volatile int &>(projectionMode) = 0;
    static_cast<volatile int &>(field_0x1C0) = -1;
}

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

// FUNCTION: 0x00832CD0
JointPrototype *CylindricalJointPrototype::Clone()
{
    CylindricalJointPrototype *result = new CylindricalJointPrototype(L"");
    CopyCommonFieldsTo(result);
    return result;
}

// FUNCTION: 0x00832D80
D6JointPrototype *D6JointPrototype::Clone()
{
    D6JointPrototype *dest = new D6JointPrototype(L"");
    CopyCommonFieldsTo(dest);
    dest->xMotion = xMotion;
    dest->yMotion = yMotion;
    dest->zMotion = zMotion;
    dest->swing1Motion = swing1Motion;
    dest->swing2Motion = swing2Motion;
    dest->twistMotion = twistMotion;
    dest->linearLimit = linearLimit;
    dest->swing1Limit = swing1Limit;
    dest->swing2Limit = swing2Limit;
    dest->twistLow = twistLow;
    dest->twistHigh = twistHigh;
    dest->xDrive = xDrive;
    dest->yDrive = yDrive;
    dest->zDrive = zDrive;
    dest->swingDrive = swingDrive;
    dest->twistDrive = twistDrive;
    dest->slerpDrive = slerpDrive;
    dest->drivePosition.v = drivePosition.v;
    dest->driveOrientation.x = driveOrientation.x;
    dest->driveOrientation.y = driveOrientation.y;
    dest->driveOrientation.z = driveOrientation.z;
    dest->driveOrientation.w = driveOrientation.w;
    dest->driveLinearVelocity = driveLinearVelocity;
    dest->driveAngularVelocity = driveAngularVelocity;
    dest->projectionMode = projectionMode;
    dest->projectionDistance = projectionDistance;
    dest->projectionAngle = projectionAngle;
    dest->gearRatio = gearRatio;
    dest->field_0x1C0 = field_0x1C0;
    // The executable repeats the assignment to the same inherited string.
    dest->name = name;
    dest->name = name;
    dest->name = name;
    dest->name = name;
    return dest;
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

// FUNCTION: 0x00833250
PulleyJointPrototype *PulleyJointPrototype::Clone()
{
    PulleyJointPrototype *dest = new PulleyJointPrototype(L"");
    CopyCommonFieldsTo(dest);
    dest->pulleyA = pulleyA;
    dest->pulleyB = pulleyB;
    dest->distance = distance;
    dest->stiffness = stiffness;
    dest->ratio = ratio;
    dest->flags = flags;
    dest->motor = motor;
    return dest;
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

// FUNCTION: 0x008334E0
JointPrototype *SphericalJointPrototype::Clone()
{
    SphericalJointPrototype *dest = new SphericalJointPrototype(L"");
    CopyCommonFieldsTo(dest);
    dest->twist.low = twist.low;
    dest->twist.high = twist.high;
    dest->swingAxis = swingAxis;
    dest->twist.projectionDistance = twist.projectionDistance;
    dest->springs.twist = springs.twist;
    dest->springs.swing = springs.swing;
    dest->springs.joint = springs.joint;
    dest->flags = flags;
    return dest;
}
} // namespace Physics

// FUNCTION: 0x00AD3830 Physics::`dynamic initializer for 's_infinity''
