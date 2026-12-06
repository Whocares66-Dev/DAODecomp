// The original translation unit of the object 0x00830CF0..0x00837090 (tools/tu_map.py), functions in exe order.

#include "PCH/PhysicsPCH.h"
#ifndef WIN32
#define WIN32
#endif
#define NX_DISABLE_FLUIDS
#define NX_DISABLE_CLOTH
#define NX_DISABLE_SOFTBODY
#include <string.h>
namespace nx_header_workaround
{
#include <NxMat34.h>
}
#pragma push_macro("min")
#pragma push_macro("max")
#undef min
#undef max
#include <NxPhysics.h>
#pragma pop_macro("max")
#pragma pop_macro("min")
#include "VC8StringOperations.h"
#include "Physics/D6Joint.h"
#include "Physics/DistanceJoint.h"
#include "Physics/FixedJoint.h"
#include "Physics/PointInPlaneJoint.h"
#include "Physics/PointOnLineJoint.h"
#include "Physics/PrismaticJoint.h"
#include "Physics/PulleyJoint.h"
#include "Physics/RevoluteJoint.h"
#include "Physics/SphericalJoint.h"
#include "Physics/CylindricalJoint.h"
#include "Physics/JointPrototype.h"
#include "Physics/D6JointPrototype.h"
#include "Physics/FixedJointPrototype.h"
#include "Physics/CylindricalJointPrototype.h"
#include "Physics/SphericalJointPrototype.h"
#include "Physics/PulleyJointPrototype.h"
#include "Physics/RevoluteJointPrototype.h"
#include "Physics/DistanceJointPrototype.h"
#include "Physics/PointInPlaneJointPrototype.h"
#include "Physics/PointOnLineJointPrototype.h"
#include "Physics/PrismaticJointPrototype.h"
#include "Physics/ShapePrototype.h"
#include "Physics/PhysicsActor.h"
#include "Physics/PhysicsScene.h"
#include "Graphics/IMemoryFootprint.h"
#include "ECBase/ECString.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <limits>
#pragma intrinsic(_ReadWriteBarrier)

void __cdecl operator delete(void *) throw();

extern const float DAT_00B2740C;

__forceinline void CopyMatrix(Math::Matrix4x4f *d, const Math::Matrix4x4f *s)
{
    d->row[0] = s->row[0];
    d->row[1] = s->row[1];
    d->row[2] = s->row[2];
    d->row[3] = s->row[3];
}

inline Physics::PrismaticJointPrototype::PrismaticJointPrototype(const ECBase::ECString &name) : JointPrototype(name)
{
}

inline Physics::PrismaticJointPrototype::~PrismaticJointPrototype()
{
}

namespace Physics
{
NxVec3 __cdecl ToNxVec3(const float *value);

void *__cdecl ToNxQuat(void *out, void *in);

NxJointLimitDesc ToNxJointLimitDesc(const float *value);

NxJointLimitSoftDesc ToNxJointLimitSoftDesc(const void *value);

NxJointDriveDesc ToNxJointDriveDesc(const void *value);

NxMotorDesc ToNxMotorDesc(const float *value);

int ToNxD6JointMotion(int *motion);

int ToNxJointProjectionMode(int *mode);

static __forceinline PhysicsActor *AsPhysicsActor(ActorRef *ref)
{
    return reinterpret_cast<PhysicsActor *>(ref);
}

#define ToNxSpringDesc(ptr) (reinterpret_cast<const NxSpringDesc &>(ToNxVec3(ptr)))

// Startup-constructed empty string preceding Physics::s_infinity (0x00C39AB4; init 0x00AD3810, atexit 0x00AD8A70).
static ECBase::ECString s_physicsDefaultName;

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

// The executable folds this override into JointPrototype::GetMemoryFootprint.
void CylindricalJointPrototype::GetMemoryFootprint(int *size, int *other)
{
    *size = sizeof(*this);
    *other = 0;
}

// The executable folds this override with ShapePrototype::GetMemoryFootprint at
// 0x008323E0.
void PulleyJointPrototype::GetMemoryFootprint(int *size, int *other)
{
    *size = sizeof(*this);
    *other = 0;
}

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

// PhysX's inline Nx*JointDesc virtuals, emitted with the descriptors' vftables by
// the CreateJoint methods below.
// FUNCTION: 0x00830ED0 NxPointInPlaneJointDesc::isValid
// FUNCTION: 0x008316D0 NxJointDesc::setToDefault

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

// FUNCTION: 0x008320B0
PrismaticJoint *PrismaticJoint::ScalarDelete(unsigned char flags)
{
    this->PrismaticJoint::~PrismaticJoint();
    if (flags & 1)
        operator delete(this);
    return this;
}

// FUNCTION: 0x008320E0
PulleyJoint *PulleyJoint::ScalarDelete(unsigned char flags)
{
    this->PulleyJoint::~PulleyJoint();
    if (flags & 1)
        operator delete(this);
    return this;
}

// FUNCTION: 0x00832140
SphericalJoint *SphericalJoint::ScalarDelete(unsigned char flags)
{
    this->SphericalJoint::~SphericalJoint();
    if (flags & 1)
        operator delete(this);
    return this;
}

// FUNCTION: 0x00832270
JointPrototype::JointPrototype(const ECBase::ECString &n)
    : maxForce(s_infinity), maxTorque(s_infinity), collisionEnabled(true), name(n)
{
    localAxisA = localAxisB = JointVec3(1.0f, 0.0f, 0.0f);
    localNormalA = localNormalB = JointVec3(0.0f, 0.0f, 1.0f);
    localAnchorA = localAnchorB = JointVec3(0.0f, 0.0f, 0.0f);
}

// FUNCTION: 0x00832170
JointPrototype::JointPrototype() : maxForce(s_infinity), maxTorque(s_infinity), collisionEnabled(true)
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

// FUNCTION: 0x008323E0
void ShapePrototype::GetMemoryFootprint(int *size, int *other)
{
    *size = 0xe0;
    *other = 0;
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

// FUNCTION: 0x00833670 NxJointDesc::`scalar deleting destructor'

// FUNCTION: 0x00833690
void *FixedJointPrototype::CreateJoint(ActorRef *p1, ActorRef *p2)
{
    NxFixedJointDesc desc;
    PhysicsActor *actorObjA = AsPhysicsActor(p1);
    PhysicsActor *actorObjB = AsPhysicsActor(p2);
    NxActor *a0 = actorObjA->GetNxActor(0);
    void *raw1 = actorObjB->GetNxActor(0);
    PhysicsScene *physicsScene = actorObjA->scene;
    NxScene *scene = physicsScene->nxScene;
    desc.localNormal[0] = ToNxVec3((const float *)&localAxisA);
    desc.localNormal[1] = ToNxVec3((const float *)&localAxisB);
    desc.localAxis[0] = ToNxVec3((const float *)&localNormalA);
    desc.localAxis[1] = ToNxVec3((const float *)&localNormalB);
    desc.localAnchor[0] = ToNxVec3((const float *)&localAnchorA);
    desc.localAnchor[1] = ToNxVec3((const float *)&localAnchorB);
    desc.maxForce = maxForce;
    desc.maxTorque = maxTorque;
    desc.actor[0] = a0;
    desc.actor[1] = (NxActor *)raw1;
    desc.jointFlags |= (collisionEnabled == 1);
    if (!desc.isValid())
        return 0;
    void *owner = scene->createJoint(desc);
    return new FixedJoint(owner);
}

// FUNCTION: 0x00833A70
void *SphericalJointPrototype::CreateJoint(ActorRef *a, ActorRef *b)
{
    NxSphericalJointDesc desc;
    PhysicsActor *actorA = AsPhysicsActor(a);
    PhysicsActor *actorB = AsPhysicsActor(b);
    NxActor *actor0 = actorA->GetNxActor(0);
    NxActor *actor1 = actorB->GetNxActor(0);
    PhysicsScene *owner = actorA->scene;
    NxScene *scene = owner->nxScene;
    desc.actor[1] = actor1;
    desc.actor[0] = actor0;
    desc.localNormal[0] = ToNxVec3(&localAxisA.x);
    desc.localNormal[1] = ToNxVec3(&localAxisB.x);
    desc.localAxis[0] = ToNxVec3(&localNormalA.x);
    desc.localAxis[1] = ToNxVec3(&localNormalB.x);
    desc.localAnchor[0] = ToNxVec3(&localAnchorA.x);
    desc.localAnchor[1] = ToNxVec3(&localAnchorB.x);
    desc.maxForce = maxForce;
    desc.maxTorque = maxTorque;
    desc.jointFlags |= (collisionEnabled == 1);
    desc.swingAxis = ToNxVec3(&swingAxis.x);
    desc.projectionDistance = twist.projectionDistance;
    desc.twistLimit.low = ToNxJointLimitDesc(&twist.low.value);
    desc.twistLimit.high = ToNxJointLimitDesc(&twist.high.value);
    desc.swingLimit = ToNxJointLimitDesc(&swingLimit.value);
    // The original converts each spring as a triplet, in NxSpringDesc field
    // order.
    desc.twistSpring = ToNxSpringDesc(&springs.twist.spring);
    desc.swingSpring = ToNxSpringDesc(&springs.swing.spring);
    desc.jointSpring = ToNxSpringDesc(&springs.joint.spring);
    desc.flags = GetFlags();
    desc.projectionMode = static_cast<NxJointProjectionMode>(ToNxJointProjectionMode(&projectionMode));
    if (!desc.isValid())
        return 0;
    NxJoint *joint = scene->createJoint(desc);
    return new SphericalJoint(joint);
}

// FUNCTION: 0x00834230
void *RevoluteJointPrototype::CreateJoint(ActorRef *a, ActorRef *b)
{
    NxRevoluteJointDesc desc;
    PhysicsActor *actorA = AsPhysicsActor(a);
    PhysicsActor *actorB = AsPhysicsActor(b);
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
    desc.limit.low = ToNxJointLimitDesc(&lowLimit.value);
    desc.limit.high = ToNxJointLimitDesc(&highLimit.value);
    desc.projectionDistance = projectionDistance;
    desc.projectionAngle = projectionAngle;
    desc.flags = GetFlags();
    desc.projectionMode = static_cast<NxJointProjectionMode>(ToNxJointProjectionMode(&options.projectionMode));
    // The original converts the spring as a triplet, in NxSpringDesc field order.
    desc.spring = ToNxSpringDesc(&spring.x);
    desc.motor = ToNxMotorDesc(&motor.velocity);
    if (!desc.isValid())
        return 0;
    NxJoint *joint = scene->createJoint(desc);
    return new RevoluteJoint(joint);
}

// FUNCTION: 0x008348C0
void *CylindricalJointPrototype::CreateJoint(ActorRef *a, ActorRef *b)
{
    NxCylindricalJointDesc desc;
    PhysicsActor *actorObjA = AsPhysicsActor(a);
    PhysicsActor *actorObjB = AsPhysicsActor(b);
    NxActor *actorA = actorObjA->GetNxActor(0);
    NxActor *actorB = actorObjB->GetNxActor(0);
    PhysicsScene *physicsScene = actorObjA->scene;
    NxScene *scene = physicsScene->nxScene;
    desc.actor[0] = actorA;
    desc.actor[1] = actorB;
    desc.localNormal[0] = ToNxVec3(&localAxisA.x);
    desc.localNormal[1] = ToNxVec3(&localAxisB.x);
    desc.localAxis[0] = ToNxVec3(&localNormalA.x);
    desc.localAxis[1] = ToNxVec3(&localNormalB.x);
    desc.localAnchor[0] = ToNxVec3(&localAnchorA.x);
    desc.localAnchor[1] = ToNxVec3(&localAnchorB.x);
    desc.maxForce = maxForce;
    desc.maxTorque = maxTorque;
    desc.jointFlags |= (collisionEnabled == 1);
    if (!desc.isValid())
        return 0;
    NxJoint *joint = scene->createJoint(desc);
    return new CylindricalJoint(joint);
}

// FUNCTION: 0x00834CA0
void *DistanceJointPrototype::CreateJoint(ActorRef *a, ActorRef *b)
{
    NxDistanceJointDesc desc;
    PhysicsActor *actorA = AsPhysicsActor(a);
    PhysicsActor *actorB = AsPhysicsActor(b);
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
    desc.maxDistance = maxDistance;
    desc.minDistance = minDistance;
    desc.jointFlags |= (collisionEnabled == 1);
    // The original converts the spring as a triplet, in NxSpringDesc field order.
    desc.spring = ToNxSpringDesc(&spring.x);
    desc.flags = GetFlags();
    if (!desc.isValid())
        return 0;
    NxJoint *joint = scene->createJoint(desc);
    return new DistanceJoint(joint);
}

// FUNCTION: 0x008351A0
void *PointInPlaneJointPrototype::CreateJoint(ActorRef *a, ActorRef *b)
{
    NxPointInPlaneJointDesc desc;
    PhysicsActor *actorObjA = AsPhysicsActor(a);
    PhysicsActor *actorObjB = AsPhysicsActor(b);
    NxActor *actorA = actorObjA->GetNxActor(0);
    NxActor *actorB = actorObjB->GetNxActor(0);
    PhysicsScene *physicsScene = actorObjA->scene;
    NxScene *scene = physicsScene->nxScene;
    desc.actor[0] = actorA;
    desc.actor[1] = actorB;
    desc.localNormal[0] = ToNxVec3(&localAxisA.x);
    desc.localNormal[1] = ToNxVec3(&localAxisB.x);
    desc.localAxis[0] = ToNxVec3(&localNormalA.x);
    desc.localAxis[1] = ToNxVec3(&localNormalB.x);
    desc.localAnchor[0] = ToNxVec3(&localAnchorA.x);
    desc.localAnchor[1] = ToNxVec3(&localAnchorB.x);
    desc.maxForce = maxForce;
    desc.maxTorque = maxTorque;
    desc.jointFlags |= (collisionEnabled == 1);
    if (!desc.isValid())
        return 0;
    NxJoint *joint = scene->createJoint(desc);
    return new PointInPlaneJoint(joint);
}

// FUNCTION: 0x00835580
void *PointOnLineJointPrototype::CreateJoint(ActorRef *a, ActorRef *b)
{
    NxPointOnLineJointDesc desc;
    PhysicsActor *actorObjA = AsPhysicsActor(a);
    PhysicsActor *actorObjB = AsPhysicsActor(b);
    NxActor *actorA = actorObjA->GetNxActor(0);
    NxActor *actorB = actorObjB->GetNxActor(0);
    PhysicsScene *physicsScene = actorObjA->scene;
    NxScene *scene = physicsScene->nxScene;
    desc.actor[0] = actorA;
    desc.actor[1] = actorB;
    desc.localNormal[0] = ToNxVec3(&localAxisA.x);
    desc.localNormal[1] = ToNxVec3(&localAxisB.x);
    desc.localAxis[0] = ToNxVec3(&localNormalA.x);
    desc.localAxis[1] = ToNxVec3(&localNormalB.x);
    desc.localAnchor[0] = ToNxVec3(&localAnchorA.x);
    desc.localAnchor[1] = ToNxVec3(&localAnchorB.x);
    desc.maxForce = maxForce;
    desc.maxTorque = maxTorque;
    desc.jointFlags |= (collisionEnabled == 1);
    if (!desc.isValid())
        return 0;
    NxJoint *joint = scene->createJoint(desc);
    return new PointOnLineJoint(joint);
}

// FUNCTION: 0x00835960
void *PrismaticJointPrototype::CreateJoint(ActorRef *a, ActorRef *b)
{
    NxPrismaticJointDesc desc;
    PhysicsActor *actorObjA = AsPhysicsActor(a);
    PhysicsActor *actorObjB = AsPhysicsActor(b);
    NxActor *actorA = actorObjA->GetNxActor(0);
    NxActor *actorB = actorObjB->GetNxActor(0);
    PhysicsScene *physicsScene = actorObjA->scene;
    NxScene *scene = physicsScene->nxScene;
    desc.actor[1] = actorB;
    desc.actor[0] = actorA;
    desc.localNormal[0] = ToNxVec3(&localAxisA.x);
    desc.localNormal[1] = ToNxVec3(&localAxisB.x);
    desc.localAxis[0] = ToNxVec3(&localNormalA.x);
    desc.localAxis[1] = ToNxVec3(&localNormalB.x);
    desc.localAnchor[0] = ToNxVec3(&localAnchorA.x);
    desc.localAnchor[1] = ToNxVec3(&localAnchorB.x);
    desc.maxForce = maxForce;
    desc.maxTorque = maxTorque;
    desc.jointFlags |= (collisionEnabled == 1);
    if (!desc.isValid())
        return 0;
    NxJoint *joint = scene->createJoint(desc);
    return new PrismaticJoint(joint);
}

// FUNCTION: 0x00835D40
void *PulleyJointPrototype::CreateJoint(ActorRef *a, ActorRef *b)
{
    NxPulleyJointDesc desc;
    PhysicsActor *actorA = AsPhysicsActor(a);
    PhysicsActor *actorB = AsPhysicsActor(b);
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
    desc.pulley[0] = ToNxVec3(&pulleyA.x);
    desc.pulley[1] = ToNxVec3(&pulleyB.x);
    desc.distance = distance;
    desc.stiffness = stiffness;
    desc.ratio = ratio;
    desc.flags = GetFlags();
    desc.motor = ToNxMotorDesc(&motor.velocity);
    if (!desc.isValid())
        return 0;
    NxJoint *joint = scene->createJoint(desc);
    return new PulleyJoint(joint);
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

// FUNCTION: 0x00836DD0
JointPrototype *FixedJointPrototype::Clone()
{
    JointPrototype *result = new FixedJointPrototype(L"");
    CopyCommonFieldsTo(result);
    return result;
}

// FUNCTION: 0x00836E80
JointPrototype *PointInPlaneJointPrototype::Clone()
{
    JointPrototype *n = new PointInPlaneJointPrototype(L"");
    CopyCommonFieldsTo(n);
    return n;
}

// FUNCTION: 0x00836F30
JointPrototype *PointOnLineJointPrototype::Clone()
{
    JointPrototype *r = new PointOnLineJointPrototype(L"");
    this->CopyCommonFieldsTo(r);
    return r;
}

// FUNCTION: 0x00836FE0
JointPrototype *PrismaticJointPrototype::Clone()
{
    JointPrototype *result = new PrismaticJointPrototype(L"");
    CopyCommonFieldsTo(result);
    return result;
}

} // namespace Physics

// FUNCTION: 0x00AD3830 Physics::`dynamic initializer for 's_infinity''
