// The original translation unit of the object 0x00832CD0..0x00833670 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "VC8StringOperations.h"
#include "Physics/JointPrototype.h"
#include "Physics/D6JointPrototype.h"
#include "Physics/D6Joint.h"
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
#include "Physics/SphericalJoint.h"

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
#include "Physics/PulleyJoint.h"

namespace Physics
{
NxMotorDesc ToNxMotorDesc(const float *value);

// From src/Physics/0x005AF1F0_Physics_JointPrototype_JointPrototype.cpp
// FUNCTION: 0x005AF1F0
JointPrototype::~JointPrototype()
{
}

// The compiler's scalar deleting destructor, emitted with the vftable in this
// file.
// FUNCTION: 0x005AF250 Physics::JointPrototype::`scalar deleting destructor'

// FUNCTION: 0x005AF290
void JointPrototype::GetMemoryFootprint(int *size, int *second)
{
    *size = sizeof(*this);
    *second = 0;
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

// FUNCTION: 0x008362B0
void *D6JointPrototype::CreateJoint(ActorRef *a, ActorRef *b)
{
    NxD6JointDesc desc;
    PhysicsActor *actorA = reinterpret_cast<PhysicsActor *>(a);
    PhysicsActor *actorB = reinterpret_cast<PhysicsActor *>(b);
    NxActor *actor0 = actorA->GetNxActor(0);
    NxActor *actor1 = actorB->GetNxActor(0);
    PhysicsScene *owner = actorA->scene;
    NxScene *scene = owner->nxScene;
    desc.actor[0] = actor0;
    desc.actor[1] = actor1;
    desc.localNormal[0] = ToNxVec3(&localAxisA.x);
    desc.localNormal[1] = ToNxVec3(&localAxisB.x);
    desc.localAxis[0] = ToNxVec3(&localNormalA.x);
    desc.localAxis[1] = ToNxVec3(&localNormalB.x);
    desc.localAnchor[0] = ToNxVec3(&localAnchorA.x);
    desc.localAnchor[1] = ToNxVec3(&localAnchorB.x);
    desc.maxForce = maxForce;
    desc.maxTorque = maxTorque;
    desc.jointFlags |= (collisionEnabled == 1);
    desc.xMotion = static_cast<NxD6JointMotion>(ToNxD6JointMotion(&xMotion));
    desc.yMotion = static_cast<NxD6JointMotion>(ToNxD6JointMotion(&yMotion));
    desc.zMotion = static_cast<NxD6JointMotion>(ToNxD6JointMotion(&zMotion));
    desc.swing1Motion = static_cast<NxD6JointMotion>(ToNxD6JointMotion(&swing1Motion));
    desc.swing2Motion = static_cast<NxD6JointMotion>(ToNxD6JointMotion(&swing2Motion));
    desc.twistMotion = static_cast<NxD6JointMotion>(ToNxD6JointMotion(&twistMotion));
    desc.linearLimit = ToNxJointLimitSoftDesc(&linearLimit);
    desc.swing1Limit = ToNxJointLimitSoftDesc(&swing1Limit);
    desc.swing2Limit = ToNxJointLimitSoftDesc(&swing2Limit);
    desc.twistLimit.low = ToNxJointLimitSoftDesc(&twistLow);
    desc.twistLimit.high = ToNxJointLimitSoftDesc(&twistHigh);
    desc.xDrive = ToNxJointDriveDesc(&xDrive);
    desc.yDrive = ToNxJointDriveDesc(&yDrive);
    desc.zDrive = ToNxJointDriveDesc(&zDrive);
    desc.swingDrive = ToNxJointDriveDesc(&swingDrive);
    desc.twistDrive = ToNxJointDriveDesc(&twistDrive);
    desc.slerpDrive = ToNxJointDriveDesc(&slerpDrive);
    desc.drivePosition = ToNxVec3(&drivePosition.x);
    {
        NxQuat q;
        desc.driveOrientation = *static_cast<NxQuat *>(ToNxQuat(&q, &driveOrientation.x));
    }
    desc.driveLinearVelocity = ToNxVec3(&driveLinearVelocity.x);
    desc.driveAngularVelocity = ToNxVec3(&driveAngularVelocity.x);
    desc.projectionMode = static_cast<NxJointProjectionMode>(ToNxJointProjectionMode(&projectionMode));
    desc.projectionDistance = projectionDistance;
    desc.projectionAngle = projectionAngle;
    desc.gearRatio = gearRatio;
    desc.flags = GetFlags();
    if (!desc.isValid())
        return 0;
    NxJoint *joint = scene->createJoint(desc);
    return new D6Joint(joint);
}
} // namespace Physics
