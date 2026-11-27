#include "Physics/PointInPlaneJoint.h"
#include "Physics/PointInPlaneJointPrototype.h"
#include "Physics/PhysicsActor.h"
#include "Physics/PhysicsScene.h"

namespace Physics {
NxVec3 ToNxVec3(const JointVec3 &v);
}

// The executable folds this override into JointPrototype::GetMemoryFootprint.
void Physics::PointInPlaneJointPrototype::GetMemoryFootprint(int *size,
                                                             int *other) {
  *size = sizeof(*this);
  *other = 0;
}

// FUNCTION: 0x005AF2E0
Physics::PointInPlaneJointPrototype::PointInPlaneJointPrototype() {}

// The compiler's scalar deleting destructor, emitted with the vftable in this
// file.
// FUNCTION: 0x005AF300 Physics::PointInPlaneJointPrototype::`scalar deleting destructor'

// FUNCTION: 0x008351A0
void *Physics::PointInPlaneJointPrototype::CreateJoint(ActorRef *a,
                                                       ActorRef *b) {
  NxPointInPlaneJointDesc desc;
  PhysicsActor *actorObjA = reinterpret_cast<PhysicsActor *>(a);
  PhysicsActor *actorObjB = reinterpret_cast<PhysicsActor *>(b);
  NxActor *actorA = actorObjA->GetNxActor(0);
  NxActor *actorB = actorObjB->GetNxActor(0);
  PhysicsScene *physicsScene = actorObjA->scene;
  NxScene *scene = physicsScene->nxScene;
  desc.actor[0] = actorA;
  desc.actor[1] = actorB;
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
  return new Physics::PointInPlaneJoint(joint);
}

// FUNCTION: 0x00836E80
Physics::JointPrototype *Physics::PointInPlaneJointPrototype::Clone() {
  JointPrototype *n = new PointInPlaneJointPrototype(L"");
  CopyCommonFieldsTo(n);
  return n;
}
