#include "Physics/DistanceJointPrototype.h"
#include "Physics/DistanceJoint.h"
#include "Physics/PhysicsActor.h"
#include "Physics/PhysicsScene.h"

namespace Physics
{

NxVec3 ToNxVec3(const float *value);
// FUNCTION: 0x00830D30
unsigned int DistanceJointPrototype::GetFlags()
{
    return flags & 7;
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

// FUNCTION: 0x00834CA0
void *DistanceJointPrototype::CreateJoint(ActorRef *a, ActorRef *b)
{
    NxDistanceJointDesc desc;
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
    desc.maxDistance = maxDistance;
    desc.minDistance = minDistance;
    desc.jointFlags |= (collisionEnabled == 1);
    // The original converts the spring as a triplet, in NxSpringDesc field order.
    desc.spring = reinterpret_cast<const NxSpringDesc &>(ToNxVec3(&spring.x));
    desc.flags = GetFlags();
    if (!desc.isValid())
        return 0;
    NxJoint *joint = scene->createJoint(desc);
    return new DistanceJoint(joint);
}
} // namespace Physics
