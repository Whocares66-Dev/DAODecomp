#include "Physics/FixedJoint.h"
#include "Physics/FixedJointPrototype.h"

// The executable folds this override into JointPrototype::GetMemoryFootprint.
void Physics::FixedJointPrototype::GetMemoryFootprint(int *size, int *other)
{
    *size = sizeof(*this);
    *other = 0;
}

namespace Physics
{
NxVec3 ToNxVec3(const __m128 &v);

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
    typedef NxActor *(__thiscall * GetActorFn)(void *, int);
    NxFixedJointDesc desc;
    NxActor *a0 = ((GetActorFn)(*(void ***)p1)[28])(p1, 0);
    void *raw1 = ((GetActorFn)(*(void ***)p2)[28])(p2, 0);
    char *mid = *(char **)((char *)p1 + 8);
    NxScene *scene = *(NxScene **)(mid + 0x24);
    desc.localNormal[0] = ToNxVec3(localAxisA);
    desc.localNormal[1] = ToNxVec3(localAxisB);
    desc.localAxis[0] = ToNxVec3(localNormalA);
    desc.localAxis[1] = ToNxVec3(localNormalB);
    desc.localAnchor[0] = ToNxVec3(localAnchorA);
    desc.localAnchor[1] = ToNxVec3(localAnchorB);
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
