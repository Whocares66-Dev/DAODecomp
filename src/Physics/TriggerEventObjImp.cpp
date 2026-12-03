#include "Physics/TriggerEventObjImp.h"

class NxVec3;

namespace Physics
{
NxVec3 __cdecl ToNxVec3(const float *src);
}

// From src/Physics/0x00838CF0_Physics_TriggerEventObjImp_ReadShape.cpp
// FUNCTION: 0x00838CF0
void Physics::TriggerEventObjImp::ReadShape()
{
    actor = (Inner *)shape->GetActor();
    actorGroup = shape->GetActor()->GetGroup();
    struct Out3
    {
        int a, b, c;
    } out1;
    Vec4 v1;
    if (shape->GetActor()->IsDynamic())
    {
        float *r = shape->GetActor()->GetLinearVelocity(&out1);
        _mm_store_ps((float *)&linearVelocity, *(__m128 *)reinterpret_cast<float *(__cdecl *)(float *, const float *)>(
                                                   &ToNxVec3)((float *)&v1, r));
    }
    else
    {
        linearVelocity.x = 0.0f;
        linearVelocity.y = 0.0f;
        linearVelocity.z = 0.0f;
    }
    groupsMaskBits0 = *shape->GetGroupsMask(&v1);
    float *r2 = shape->GetActor()->GetGlobalPosition(&out1);
    _mm_store_ps((float *)&globalPosition,
                 *(__m128 *)reinterpret_cast<float *(__cdecl *)(float *, const float *)>(&ToNxVec3)((float *)&v1, r2));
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
