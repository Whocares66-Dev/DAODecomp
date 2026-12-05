#include "Physics/Joint.h"
#include "WideStringStream.h"

namespace Physics
{
class PhysicsActor;
PhysicsActor *__cdecl GetActorOwner(NxActor *actor);
} // namespace Physics

namespace Physics
{
class JointOwner
{
  public:
    virtual void unk00();
    virtual void unk04();
    virtual void unk08();
    virtual void unk0C();
    virtual void unk10();
    virtual void unk14();
    virtual void unk18();
    virtual void unk1C();
    virtual void unk20();
    virtual void unk24();
    virtual void unk28();
    virtual void unk2C();
    virtual void unk30();
    virtual void unk34();
    virtual void unk38();
    virtual void unk3C();
    virtual void unk40();
    virtual void unk44();
    virtual void unk48();
    virtual void unk4C();
    virtual void unk50();
    virtual void unk54();
    virtual void unk58();
    virtual void unk5C();
    virtual class JointBody *GetBody();
};
} // namespace Physics

namespace Physics
{
class JointBody
{
  public:
    virtual void unk00();
    virtual void unk04();
    virtual void unk08();
    virtual void unk0C();
    virtual void unk10();
    virtual void unk14();
    virtual void unk18();
    virtual void unk1C();
    virtual void unk20();
    virtual void unk24();
    virtual void SetOwner(void *owner);
};
} // namespace Physics

void *__cdecl operator new(unsigned int);

void __cdecl operator delete(void *) throw();

// From src/Physics/0x0083A620_Physics_Joint_GetActors.cpp
namespace Physics
{
// FUNCTION: 0x0083A620
void Joint::GetActors(void **out1, void **out2)
{
    *out1 = 0;
    *out2 = 0;
    if (nxJoint)
    {
        NxActor *a;
        NxActor *b;
        nxJoint->getActors(&a, &b);
        if (a)
            *out1 = GetActorOwner(a);
        if (b)
            *out2 = GetActorOwner(b);
    }
}
} // namespace Physics

// Emit the inline destructor for the owner-unit byte and vftable checks.
#pragma inline_depth(0)
namespace Physics
{
void DestroyIPhysicsJointInPlace(IPhysicsJoint *joint)
{
    joint->IPhysicsJoint::~IPhysicsJoint();
}
} // namespace Physics
#pragma inline_depth()

// FUNCTION: 0x0083A680 Physics::IPhysicsJoint::~IPhysicsJoint

// From src/Physics/0x0083A6B0_Physics_Joint_Joint.cpp
// FUNCTION: 0x0083A6B0
Physics::Joint::Joint(void *owner)
{
    field4 = (JointOwner *)owner;
    static_cast<NxJoint *>(owner)->userData = this;
}

// From src/Physics/0x0083A6D0_Physics_Joint_Joint.cpp
// FUNCTION: 0x0083A6D0
Physics::Joint::~Joint()
{
    Physics::JointBody *body = field4->GetBody();
    body->SetOwner(field4);
}

// From src/Physics/0x0083A740_Physics_Joint_scalardeletingdestructor.cpp
namespace Physics
{
// FUNCTION: 0x0083A740
Joint *Joint::ScalarDelete(unsigned char flags)
{
    this->Joint::~Joint();
    if (flags & 1)
        operator delete(this);
    return this;
}
} // namespace Physics

// NxJointDesc's inline virtuals, emitted with its vftable (SetProperty's joint
// descriptors).
// FUNCTION: 0x008316D0 NxJointDesc::setToDefault
// FUNCTION: 0x00833670 NxJointDesc::`scalar deleting destructor'

// From src/Physics/0x0083A760_Physics_Joint_SetProperty.cpp
namespace Physics
{
// FUNCTION: 0x0083A760
const wchar_t *Joint::SetProperty(ECBase::ECString &name, const ECBase::ECString &value)
{
    if (!nxJoint)
        return L"Joint not initialized";
    WideStringStream stream;
    stream.ResetWideStringStream(value);
    float f;
    if (nxJoint->is(NX_JOINT_DISTANCE))
    {
        NxDistanceJointDesc desc;
        nxJoint->isDistanceJoint()->saveToDesc(desc);
        if (name == L"dist_min")
        {
            if (stream.AtEnd() == 1)
                return L"Wrong arguments";
            stream.stream >> f;
            desc.minDistance = f;
        }
        else if (name == L"dist_max")
        {
            if (stream.AtEnd() == 1)
                return L"Wrong arguments";
            stream.stream >> f;
            desc.maxDistance = f;
        }
        else
            return L"Wrong property";
        nxJoint->isDistanceJoint()->loadFromDesc(desc);
    }
    else if (nxJoint->is(NX_JOINT_REVOLUTE))
    {
        if (name == L"angle_min")
        {
            if (stream.AtEnd() == 1)
                return L"Wrong arguments";
            NxJointLimitPairDesc limits;
            nxJoint->isRevoluteJoint()->getLimits(limits);
            stream.stream >> f;
            limits.low.value = f;
            nxJoint->isRevoluteJoint()->setLimits(limits);
        }
        else if (name == L"angle_max")
        {
            if (stream.AtEnd() == 1)
                return L"Wrong arguments";
            NxJointLimitPairDesc limits;
            nxJoint->isRevoluteJoint()->getLimits(limits);
            stream.stream >> f;
            limits.high.value = f;
            nxJoint->isRevoluteJoint()->setLimits(limits);
        }
        else
            return L"Wrong property";
    }
    else if (nxJoint->is(NX_JOINT_SPHERICAL))
    {
        NxSphericalJointDesc desc;
        nxJoint->isSphericalJoint()->saveToDesc(desc);
        if (name == L"swing_value")
        {
            if (stream.AtEnd() == 1)
                return L"Wrong arguments";
            stream.stream >> f;
            desc.swingLimit.value = f;
        }
        else if (name == L"swing_restitution")
        {
            if (stream.AtEnd() == 1)
                return L"Wrong arguments";
            stream.stream >> f;
            desc.swingLimit.restitution = f;
        }
        else if (name == L"swing_hardness")
        {
            if (stream.AtEnd() == 1)
                return L"Wrong arguments";
            stream.stream >> f;
            desc.swingLimit.hardness = f;
        }
        else if (name == L"twist_angle_min")
        {
            if (stream.AtEnd() == 1)
                return L"Wrong arguments";
            stream.stream >> f;
            desc.twistLimit.low.value = f;
        }
        else if (name == L"twist_angle_max")
        {
            if (stream.AtEnd() == 1)
                return L"Wrong arguments";
            float high;
            stream.stream >> high;
            desc.twistLimit.high.value = high;
        }
        else
            return L"Wrong property";
        nxJoint->isSphericalJoint()->loadFromDesc(desc);
    }
    else
        return L"Wrong property";
    return L"Success";
}
} // namespace Physics
