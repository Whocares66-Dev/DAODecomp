// The original translation unit of the object 0x00833690..0x008362B0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "Physics/FixedJoint.h"
#include "Physics/FixedJointPrototype.h"
#include "Physics/PhysicsActor.h"
#include "Physics/PhysicsScene.h"

namespace Physics
{
NxVec3 __cdecl ToNxVec3(const float *v);

// From
// src/Physics/0x005AF270_Physics_FixedJointPrototype_FixedJointPrototype.cpp

} // namespace Physics

#include "Physics/SphericalJointPrototype.h"
#include "Physics/SphericalJoint.h"
#include <intrin.h>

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

} // namespace Physics

#include "Physics/PulleyJointPrototype.h"
#include "Physics/PulleyJoint.h"

namespace Physics
{
NxMotorDesc ToNxMotorDesc(const float *value);

}

#include "Physics/CylindricalJoint.h"
#include "Physics/CylindricalJointPrototype.h"
#include "Physics/RevoluteJointPrototype.h"
#include "Physics/RevoluteJoint.h"
#include "Physics/DistanceJointPrototype.h"
#include "Physics/DistanceJoint.h"
#include "Physics/PointInPlaneJoint.h"
#include "Physics/PointInPlaneJointPrototype.h"
#include "Physics/PointOnLineJoint.h"
#include "Physics/PointOnLineJointPrototype.h"
#include "VC8StringOperations.h"
#include "Physics/PrismaticJoint.h"
#include "Physics/PrismaticJointPrototype.h"

inline Physics::PrismaticJointPrototype::PrismaticJointPrototype(const ECBase::ECString &name) : JointPrototype(name)
{
}

inline Physics::PrismaticJointPrototype::~PrismaticJointPrototype()
{
}

namespace Physics
{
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

// FUNCTION: 0x008351A0
void *Physics::PointInPlaneJointPrototype::CreateJoint(ActorRef *a, ActorRef *b)
{
    NxPointInPlaneJointDesc desc;
    PhysicsActor *actorObjA = reinterpret_cast<PhysicsActor *>(a);
    PhysicsActor *actorObjB = reinterpret_cast<PhysicsActor *>(b);
    NxActor *actorA = actorObjA->GetNxActor(0);
    NxActor *actorB = actorObjB->GetNxActor(0);
    PhysicsScene *physicsScene = actorObjA->scene;
    NxScene *scene = physicsScene->nxScene;
    desc.actor[0] = actorA;
    desc.actor[1] = actorB;
    desc.localNormal[0] = Physics::ToNxVec3(&localAxisA.x);
    desc.localNormal[1] = Physics::ToNxVec3(&localAxisB.x);
    desc.localAxis[0] = Physics::ToNxVec3(&localNormalA.x);
    desc.localAxis[1] = Physics::ToNxVec3(&localNormalB.x);
    desc.localAnchor[0] = Physics::ToNxVec3(&localAnchorA.x);
    desc.localAnchor[1] = Physics::ToNxVec3(&localAnchorB.x);
    desc.maxForce = maxForce;
    desc.maxTorque = maxTorque;
    desc.jointFlags |= (collisionEnabled == 1);
    if (!desc.isValid())
        return 0;
    NxJoint *joint = scene->createJoint(desc);
    return new Physics::PointInPlaneJoint(joint);
}

// FUNCTION: 0x00835580
void *Physics::PointOnLineJointPrototype::CreateJoint(ActorRef *a, ActorRef *b)
{
    NxPointOnLineJointDesc desc;
    PhysicsActor *actorObjA = reinterpret_cast<PhysicsActor *>(a);
    PhysicsActor *actorObjB = reinterpret_cast<PhysicsActor *>(b);
    NxActor *actorA = actorObjA->GetNxActor(0);
    NxActor *actorB = actorObjB->GetNxActor(0);
    PhysicsScene *physicsScene = actorObjA->scene;
    NxScene *scene = physicsScene->nxScene;
    desc.actor[0] = actorA;
    desc.actor[1] = actorB;
    desc.localNormal[0] = Physics::ToNxVec3(&localAxisA.x);
    desc.localNormal[1] = Physics::ToNxVec3(&localAxisB.x);
    desc.localAxis[0] = Physics::ToNxVec3(&localNormalA.x);
    desc.localAxis[1] = Physics::ToNxVec3(&localNormalB.x);
    desc.localAnchor[0] = Physics::ToNxVec3(&localAnchorA.x);
    desc.localAnchor[1] = Physics::ToNxVec3(&localAnchorB.x);
    desc.maxForce = maxForce;
    desc.maxTorque = maxTorque;
    desc.jointFlags |= (collisionEnabled == 1);
    if (!desc.isValid())
        return 0;
    NxJoint *joint = scene->createJoint(desc);
    return new Physics::PointOnLineJoint(joint);
}

// FUNCTION: 0x00835960
void *Physics::PrismaticJointPrototype::CreateJoint(ActorRef *a, ActorRef *b)
{
    NxPrismaticJointDesc desc;
    PhysicsActor *actorObjA = reinterpret_cast<PhysicsActor *>(a);
    PhysicsActor *actorObjB = reinterpret_cast<PhysicsActor *>(b);
    NxActor *actorA = actorObjA->GetNxActor(0);
    NxActor *actorB = actorObjB->GetNxActor(0);
    PhysicsScene *physicsScene = actorObjA->scene;
    NxScene *scene = physicsScene->nxScene;
    desc.actor[1] = actorB;
    desc.actor[0] = actorA;
    desc.localNormal[0] = Physics::ToNxVec3(&localAxisA.x);
    desc.localNormal[1] = Physics::ToNxVec3(&localAxisB.x);
    desc.localAxis[0] = Physics::ToNxVec3(&localNormalA.x);
    desc.localAxis[1] = Physics::ToNxVec3(&localNormalB.x);
    desc.localAnchor[0] = Physics::ToNxVec3(&localAnchorA.x);
    desc.localAnchor[1] = Physics::ToNxVec3(&localAnchorB.x);
    desc.maxForce = maxForce;
    desc.maxTorque = maxTorque;
    desc.jointFlags |= (collisionEnabled == 1);
    if (!desc.isValid())
        return 0;
    NxJoint *joint = scene->createJoint(desc);
    return new Physics::PrismaticJoint(joint);
}

namespace Physics
{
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
