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

// FUNCTION: 0x00830D20
unsigned int RevoluteJointPrototype::GetFlags()
{
    return options.flags & 7;
}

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

// FUNCTION: 0x00834230
void *RevoluteJointPrototype::CreateJoint(ActorRef *a, ActorRef *b)
{
    NxRevoluteJointDesc desc;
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
    desc.limit.low = ToNxJointLimitDesc(&lowLimit.value);
    desc.limit.high = ToNxJointLimitDesc(&highLimit.value);
    desc.projectionDistance = projectionDistance;
    desc.projectionAngle = projectionAngle;
    desc.flags = GetFlags();
    desc.projectionMode = static_cast<NxJointProjectionMode>(ToNxJointProjectionMode(&options.projectionMode));
    // The original converts the spring as a triplet, in NxSpringDesc field order.
    desc.spring = reinterpret_cast<const NxSpringDesc &>(ToNxVec3(&spring.x));
    desc.motor = ToNxMotorDesc(&motor.velocity);
    if (!desc.isValid())
        return 0;
    NxJoint *joint = scene->createJoint(desc);
    return new RevoluteJoint(joint);
}

} // namespace Physics
