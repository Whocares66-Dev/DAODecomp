#include "PCH/PhysicsPCH.h"
#ifndef WIN32
#define WIN32
#endif
#define NX_DISABLE_FLUIDS
#define NX_DISABLE_CLOTH
#define NX_DISABLE_SOFTBODY
#include <string.h>
namespace nx_header_workaround
{
#include <NxMat34.h>
}
#pragma push_macro("min")
#pragma push_macro("max")
#undef min
#undef max
#include <NxPhysics.h>
#pragma pop_macro("max")
#pragma pop_macro("min")
#include "Physics/Joint.h"
#include "WideStringStream.h"

namespace Physics
{
class PhysicsActor;

IPhysicsActor *__cdecl GetActorOwner(NxActor *actor);

} // namespace Physics
void *__cdecl operator new(unsigned int);

void __cdecl operator delete(void *) throw();

// From src/Physics/0x0083A620_Physics_Joint_GetActors.cpp

namespace Physics
{
// FUNCTION: 0x0083A620
void Joint::GetActors(IPhysicsActor **out1, IPhysicsActor **out2)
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
// FUNCTION: 0x0083A680 Physics::IPhysicsJoint::~IPhysicsJoint

// From src/Physics/0x0083A740_Physics_Joint_scalardeletingdestructor.cpp

// From src/Physics/0x0083A6B0_Physics_Joint_Joint.cpp
// FUNCTION: 0x0083A6B0
Physics::Joint::Joint(NxJoint *joint)
{
    nxJoint = joint;
    joint->userData = this;
}

// From src/Physics/0x0083A6D0_Physics_Joint_Joint.cpp
// FUNCTION: 0x0083A6D0
Physics::Joint::~Joint()
{
    nxJoint->getScene().releaseJoint(*nxJoint);
}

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
