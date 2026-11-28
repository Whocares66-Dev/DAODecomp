#include "Physics/PulleyJointPrototype.h"
#include "Physics/PulleyJoint.h"
#include "Physics/PhysicsActor.h"
#include "Physics/PhysicsScene.h"

namespace Physics
{

NxVec3 ToNxVec3(const float *value);
NxMotorDesc ToNxMotorDesc(const float *value);

// FUNCTION: 0x00830D40
unsigned int PulleyJointPrototype::GetFlags() const
{
    return flags & 3;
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

// FUNCTION: 0x00835D40
void *PulleyJointPrototype::CreateJoint(ActorRef *a, ActorRef *b)
{
    NxPulleyJointDesc desc;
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

} // namespace Physics
