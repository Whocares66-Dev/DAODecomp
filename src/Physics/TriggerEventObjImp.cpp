#include "Physics/TriggerEventObjImp.h"
#ifndef WIN32
#define WIN32
#endif
#pragma push_macro("min")
#pragma push_macro("max")
#undef min
#undef max
#include <NxPhysics.h>
#pragma pop_macro("max")
#pragma pop_macro("min")

namespace Physics
{
NxVec3 __cdecl ToNxVec3(const float *src);
}

// From src/Physics/0x00838CF0_Physics_TriggerEventObjImp_ReadShape.cpp
// FUNCTION: 0x00838CF0
void Physics::TriggerEventObjImp::ReadShape()
{
    actor = &shape->getActor();
    actorGroup = shape->getActor().getGroup();
    if (shape->getActor().isDynamic())
    {
        linearVelocity =
            reinterpret_cast<Vector3f(__cdecl *)(const NxVec3 &)>(&ToNxVec3)(shape->getActor().getLinearVelocity());
    }
    else
    {
        linearVelocity.x = 0.0f;
        linearVelocity.y = 0.0f;
        linearVelocity.z = 0.0f;
    }
    groupsMaskBits0 = shape->getGroupsMask().bits0;
    globalPosition =
        reinterpret_cast<Vector3f(__cdecl *)(const NxVec3 &)>(&ToNxVec3)(shape->getActor().getGlobalPosition());
}

// From src/Physics/0x00838E80_Physics_TriggerEventObjImp_GetActorUserData.cpp
// FUNCTION: 0x00838E80
void *Physics::TriggerEventObjImp::GetActorUserData()
{
    if (actor != 0)
    {
        return actor->userData;
    }
    return 0;
}

Physics::TriggerEventObjImp *CreateTriggerEventObjImpForVerification()
{
    return new Physics::TriggerEventObjImp;
}
