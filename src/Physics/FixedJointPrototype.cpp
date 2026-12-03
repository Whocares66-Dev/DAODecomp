#include "Physics/FixedJoint.h"
#include "Physics/FixedJointPrototype.h"
#include "Physics/PhysicsActor.h"
#include "Physics/PhysicsScene.h"

// The executable folds this override into JointPrototype::GetMemoryFootprint.
void Physics::FixedJointPrototype::GetMemoryFootprint(int *size, int *other)
{
    *size = sizeof(*this);
    *other = 0;
}

namespace Physics
{
NxVec3 __cdecl ToNxVec3(const float *v);

// From
// src/Physics/0x005AF270_Physics_FixedJointPrototype_FixedJointPrototype.cpp

// FUNCTION: 0x005AF270
Physics::FixedJointPrototype::FixedJointPrototype()
{
}

// The compiler's scalar deleting destructor, emitted with the vftable in this
// file.
// FUNCTION: 0x005AF2B0 Physics::FixedJointPrototype::`scalar deleting destructor'

// From src/Physics/0x00833690_Physics_FixedJointPrototype_CreateJoint.cpp
// FUNCTION: 0x00833690
void *FixedJointPrototype::CreateJoint(ActorRef *p1, ActorRef *p2)
{
    NxFixedJointDesc desc;
    PhysicsActor *actorObjA = reinterpret_cast<PhysicsActor *>(p1);
    PhysicsActor *actorObjB = reinterpret_cast<PhysicsActor *>(p2);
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
} // namespace Physics

// FUNCTION: 0x00836DD0
Physics::JointPrototype *Physics::FixedJointPrototype::Clone()
{
    JointPrototype *result = new FixedJointPrototype(L"");
    CopyCommonFieldsTo(result);
    return result;
}
