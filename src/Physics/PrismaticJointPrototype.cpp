#include "VC8StringOperations.h"
#include "Physics/PrismaticJoint.h"
#include "Physics/PrismaticJointPrototype.h"
#include "Physics/PhysicsActor.h"
#include "Physics/PhysicsScene.h"

namespace Physics {
NxVec3 ToNxVec3(const JointVec3 &v);
}

// The executable folds this override into JointPrototype::GetMemoryFootprint.
void Physics::PrismaticJointPrototype::GetMemoryFootprint(int *size,
                                                          int *other) {
  *size = sizeof(*this);
  *other = 0;
}

// FUNCTION: 0x005AF380
Physics::PrismaticJointPrototype::PrismaticJointPrototype()
    : JointPrototype() {}

inline Physics::PrismaticJointPrototype::PrismaticJointPrototype(
    const ECBase::ECString &name)
    : JointPrototype(name) {}

inline Physics::PrismaticJointPrototype::~PrismaticJointPrototype() {}

// FUNCTION: 0x00835960
void *Physics::PrismaticJointPrototype::CreateJoint(ActorRef *a, ActorRef *b) {
  NxPrismaticJointDesc desc;
  PhysicsActor *actorObjA = reinterpret_cast<PhysicsActor *>(a);
  PhysicsActor *actorObjB = reinterpret_cast<PhysicsActor *>(b);
  NxActor *actorA = actorObjA->GetNxActor(0);
  NxActor *actorB = actorObjB->GetNxActor(0);
  PhysicsScene *physicsScene = actorObjA->scene;
  NxScene *scene = physicsScene->nxScene;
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
  NxJoint *joint = scene->createJoint(desc);
  return new Physics::PrismaticJoint(joint);
}

// FUNCTION: 0x00836FE0
Physics::JointPrototype *Physics::PrismaticJointPrototype::Clone() {
  JointPrototype *result = new PrismaticJointPrototype(L"");
  CopyCommonFieldsTo(result);
  return result;
}
