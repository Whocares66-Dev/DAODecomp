// The original translation unit of the object 0x00838700..0x00838C50.

#ifndef WIN32
#define WIN32
#endif
#ifndef WIN32
#define WIN32
#endif
#pragma include_alias("NxMat34.h", "../../foundation/include/NxMat34.h")
#include <NxPhysics.h>
#include "ECBase/ECString.h"
#include "GraphicsStructures/Object.h"
#include "Physics/PhysicsActor.h"
#include "Physics/PhysicsNxActorVariableSet.h"
#include "Physics/PhysicsNxClothVariableSet.h"

// From src/Physics/0x00838700_Physics_PhysicsNxClothVariableSet_Apply.cpp
// FUNCTION: 0x00838700
template <> void Physics::PhysicsNxClothVariableSet<float>::Apply()
{
    switch (parameter)
    {
    case 0:
        nxCloth->setThickness(value);
        return;
    case 1:
        nxCloth->setBendingStiffness(value);
        return;
    case 2:
        nxCloth->setStretchingStiffness(value);
        return;
    case 3:
        nxCloth->setDampingCoefficient(value);
        return;
    case 4:
        nxCloth->setFriction(value);
        return;
    case 5:
        nxCloth->setPressure(value);
        return;
    case 6:
        nxCloth->setTearFactor(value);
        return;
    case 7:
        nxCloth->setCollisionResponseCoefficient(value);
        return;
    case 8:
    case 9:
        nxCloth->setAttachmentResponseCoefficient(value);
        return;
    case 11:
        nxCloth->setSleepLinearVelocity(value);
        return;
    case 12:
    case 13:
    case 14: {
        NxVec3 v = nxCloth->getExternalAcceleration();

        switch (parameter)
        {
        case 12:
            v.x = value;
            break;
        case 13:
            v.y = value;
            break;
        case 14:
            v.z = value;
            break;
        }

        nxCloth->setExternalAcceleration(v);
    }
        return;
    }
}
template class Physics::PhysicsNxClothVariableSet<float>;

extern bool g_physicsReportErrors;

namespace Physics
{

PhysicsActor *__cdecl GetActorOwner(NxActor *actor);

template <class T> bool PhysicsNxActorVariableSet<T>::IsActorVariableSet()
{
    return true;
}
template <class T> NxActor *PhysicsNxActorVariableSet<T>::GetNxActor()
{
    return nxActor;
}

template <class T> bool PhysicsNxActorVariableSet<T>::IsActorPositionSet()
{
    return false;
}
template <class T> bool PhysicsNxActorVariableSet<T>::IsActorOrientationSet()
{
    return false;
}
template <class T> bool PhysicsNxActorVariableSet<T>::IsActorPoseSet()
{
    return false;
}
template <> bool PhysicsNxActorVariableSet<NxVec3>::IsActorPositionSet()
{
    return true;
}
template <> bool PhysicsNxActorVariableSet<NxQuat>::IsActorOrientationSet()
{
    return true;
}
template <> bool PhysicsNxActorVariableSet<NxMat34>::IsActorPoseSet()
{
    return true;
}

// Emit all three vftables and their RTTI.
template PhysicsNxActorVariableSet<NxVec3>::PhysicsNxActorVariableSet();
template PhysicsNxActorVariableSet<NxQuat>::PhysicsNxActorVariableSet();
template PhysicsNxActorVariableSet<NxMat34>::PhysicsNxActorVariableSet();

template <class T> bool PhysicsNxActorVariableSet<T>::ShouldSkipApply()
{
    if (nxActor->isDynamic())
    {
        return false;
    }
    ECBase::ECString description;
    PhysicsActor *owner = static_cast<PhysicsActor *>(GetActorOwner(nxActor));
    if (owner != 0)
    {
        if (owner->GetOwnerSimulatable() != 0)
        {
            if (owner->GetOwnerSimulatable()->GetAnimatable() != 0)
            {
                Graphics::IAnimatable *animatable = owner->GetOwnerSimulatable()->GetAnimatable();
                GraphicsStructures::Object *object = static_cast<GraphicsStructures::Object *>(animatable);
                // IBaseObject slot 2 returns the model name at Object +0x14.
                description = *static_cast<ECBase::ECString *>(object->slot02());
            }
        }
    }
    return true;
}

// FUNCTION: 0x008388B0 Physics::PhysicsNxActorVariableSet<NxVec3>::ShouldSkipApply
template bool PhysicsNxActorVariableSet<NxVec3>::ShouldSkipApply();

template <class T> void PhysicsNxActorVariableSet<T>::MuteErrors()
{
    if (!nxActor->isDynamic() && muteErrors)
    {
        g_physicsReportErrors = false;
    }
}

template <class T> void PhysicsNxActorVariableSet<T>::UnmuteErrors()
{
    if (!nxActor->isDynamic() && muteErrors)
    {
        g_physicsReportErrors = true;
    }
}

// FUNCTION: 0x008389A0 Physics::PhysicsNxActorVariableSet<NxVec3>::MuteErrors
template void PhysicsNxActorVariableSet<NxVec3>::MuteErrors();

// FUNCTION: 0x008389C0 Physics::PhysicsNxActorVariableSet<NxVec3>::UnmuteErrors
template void PhysicsNxActorVariableSet<NxVec3>::UnmuteErrors();

// FUNCTION: 0x008389E0 Physics::PhysicsNxActorVariableSet<NxQuat>::MuteErrors
template void PhysicsNxActorVariableSet<NxQuat>::MuteErrors();

// FUNCTION: 0x00838A00 Physics::PhysicsNxActorVariableSet<NxQuat>::UnmuteErrors
template void PhysicsNxActorVariableSet<NxQuat>::UnmuteErrors();

// FUNCTION: 0x00838A20 Physics::PhysicsNxActorVariableSet<NxMat34>::MuteErrors
template void PhysicsNxActorVariableSet<NxMat34>::MuteErrors();

// FUNCTION: 0x00838A40 Physics::PhysicsNxActorVariableSet<NxMat34>::UnmuteErrors
template void PhysicsNxActorVariableSet<NxMat34>::UnmuteErrors();

// FUNCTION: 0x00838A60
template <> void PhysicsNxActorVariableSet<NxVec3>::Apply()
{
    if (!ShouldSkipApply())
    {
        MuteErrors();
        NxVec3 position = nxActor->getGlobalPosition();
        position.x = value.x + position.x;
        position.y = value.y + position.y;
        position.z = value.z + position.z;
        nxActor->setGlobalPosition(position);
        UnmuteErrors();
    }
}

// FUNCTION: 0x00838AD0
template <> void PhysicsNxActorVariableSet<NxQuat>::Apply()
{
    if (!ShouldSkipApply())
    {
        MuteErrors();
        NxQuat orientation = nxActor->getGlobalOrientationQuat();
        orientation = value * orientation;
        orientation.normalize();
        nxActor->setGlobalOrientationQuat(orientation);
        UnmuteErrors();
    }
}

// FUNCTION: 0x00838C50
template <> void PhysicsNxActorVariableSet<NxMat34>::Apply()
{
    if (ShouldSkipApply())
    {
        return;
    }
    MuteErrors();
    NxActor *actor = nxActor;
    if (moveGlobalPose)
    {
        actor->moveGlobalPose(value);
    }
    else
    {
        actor->setGlobalPose(value);
    }
    UnmuteErrors();
}

} // namespace Physics
