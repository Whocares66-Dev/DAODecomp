#include "Physics/CylindricalJoint.h"
#include "Physics/CylindricalJointPrototype.h"
#include "Physics/PhysicsActor.h"
#include "Physics/PhysicsScene.h"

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

// FUNCTION: 0x00832CD0
JointPrototype *CylindricalJointPrototype::Clone()
{
    CylindricalJointPrototype *result = new CylindricalJointPrototype(L"");
    CopyCommonFieldsTo(result);
    return result;
}

// FUNCTION: 0x008348C0
void *CylindricalJointPrototype::CreateJoint(ActorRef *a, ActorRef *b)
{
    NxCylindricalJointDesc desc;
    PhysicsActor *actorObjA = reinterpret_cast<PhysicsActor *>(a);
    PhysicsActor *actorObjB = reinterpret_cast<PhysicsActor *>(b);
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

} // namespace Physics
