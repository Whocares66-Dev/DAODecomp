#include "Physics/SphericalJointPrototype.h"
#include "Physics/SphericalJoint.h"
#include "Physics/PhysicsActor.h"
#include "Physics/PhysicsScene.h"
#include <intrin.h>

extern const float DAT_00AF7498;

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

__forceinline SphericalJointPrototype::TwistSettings::TwistSettings() : projectionDistance(DAT_00AF7498)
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

// FUNCTION: 0x00830CF0
unsigned int SphericalJointPrototype::GetFlags()
{
    return flags & 0x1f;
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

// FUNCTION: 0x00833A70
void *SphericalJointPrototype::CreateJoint(ActorRef *a, ActorRef *b)
{
    NxSphericalJointDesc desc;
    PhysicsActor *actorA = reinterpret_cast<PhysicsActor *>(a);
    PhysicsActor *actorB = reinterpret_cast<PhysicsActor *>(b);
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
    desc.twistSpring = reinterpret_cast<const NxSpringDesc &>(ToNxVec3(&springs.twist.spring));
    desc.swingSpring = reinterpret_cast<const NxSpringDesc &>(ToNxVec3(&springs.swing.spring));
    desc.jointSpring = reinterpret_cast<const NxSpringDesc &>(ToNxVec3(&springs.joint.spring));
    desc.flags = GetFlags();
    desc.projectionMode = static_cast<NxJointProjectionMode>(ToNxJointProjectionMode(&projectionMode));
    if (!desc.isValid())
        return 0;
    NxJoint *joint = scene->createJoint(desc);
    return new SphericalJoint(joint);
}

} // namespace Physics
