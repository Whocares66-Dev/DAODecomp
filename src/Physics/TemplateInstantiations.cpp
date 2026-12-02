#ifndef WIN32
#define WIN32
#endif
#pragma include_alias("NxMat34.h", "../../foundation/include/NxMat34.h")
#include <NxPhysics.h>

#include "Physics/PhysicsActor.h"
#include "Physics/PhysicsScene.h"

namespace Physics
{
unsigned int __cdecl GetActorObjectId(NxActor *actor); // 0x0081C970
}

// From src/Physics/0x0081E920_Physics_PhysicsActor_GetNxActor.cpp
// FUNCTION: 0x0081E920
NxActor *Physics::PhysicsActor::GetNxActor(unsigned int index)
{
    if (nxActors.InlineSize() > index)
        return nxActors[index];
    return 0;
}

// From
// src/Physics/0x00820FE0_Physics_PhysicsScene_PhysicsEntityReport_GetObjectId.cpp
// FUNCTION: 0x00820FE0
template <>
unsigned int Physics::PhysicsScene::PhysicsEntityReport<NxSweepQueryHit>::GetObjectId(NxSweepQueryHit entity)
{
    return Physics::GetActorObjectId(&entity.hitShape->getActor());
}
