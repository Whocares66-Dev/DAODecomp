#ifndef WIN32
#define WIN32
#endif
#define NX_DISABLE_FLUIDS
#define NX_DISABLE_CLOTH
#define NX_DISABLE_SOFTBODY
#include <string.h>
namespace nx_header_workaround {
#include <NxMat34.h>
}
#include <NxFoundation.h>
#include <NxJointDesc.h>
// PhysX 2.8.1 descriptor, with the redundant forwarding override omitted.
// The inherited setToDefault is the implementation named by the executable (0x008316D0).
#ifndef NX_PHYSICS_NXPRISMATICJOINTDESC
#define NX_PHYSICS_NXPRISMATICJOINTDESC
class NxPrismaticJointDesc : public NxJointDesc {
public:
    NX_INLINE NxPrismaticJointDesc() : NxJointDesc(NX_JOINT_PRISMATIC) { setToDefault(); }
    NX_INLINE bool isValid() const { return NxJointDesc::isValid(); }
};
#endif
#include "Physics/PrismaticJoint.h"
#include "Physics/PrismaticJointPrototype.h"
#include "Physics/PhysicsActor.h"
#include "Physics/PhysicsScene.h"

namespace Physics {
NxVec3 ToNxVec3(const JointVec3& v);
}

// FUNCTION: 0x00835960
void* Physics::PrismaticJointPrototype::CreateJoint(ActorRef* a, ActorRef* b)
{
    NxPrismaticJointDesc desc;
    PhysicsActor* actorObjA = reinterpret_cast<PhysicsActor*>(a);
    PhysicsActor* actorObjB = reinterpret_cast<PhysicsActor*>(b);
    NxActor* actorA = actorObjA->GetNxActor(0);
    NxActor* actorB = actorObjB->GetNxActor(0);
    PhysicsScene* physicsScene = actorObjA->scene;
    NxScene* scene = physicsScene->nxScene;
    desc.actor[1] = actorB;
    desc.actor[0] = actorA;
    desc.localNormal[0] = Physics::ToNxVec3(localAxisA);
    desc.localNormal[1] = Physics::ToNxVec3(localAxisB);
    desc.localAxis[0] = Physics::ToNxVec3(localNormalA);
    desc.localAxis[1] = Physics::ToNxVec3(localNormalB);
    desc.localAnchor[0] = Physics::ToNxVec3(localAnchorA);
    desc.localAnchor[1] = Physics::ToNxVec3(localAnchorB);
    desc.maxForce = maxForce;
    desc.maxTorque = maxTorque;
    desc.jointFlags |= (collisionEnabled == 1);
    if (!desc.isValid())
        return 0;
    NxJoint* joint = scene->createJoint(desc);
    return new Physics::PrismaticJoint(joint);
}
