#include "Physics/TriggerEventObjImp.h"

namespace Physics
{
float *ToNxVec3(float *dst, const float *src);
}

// From src/Physics/0x00838CF0_Physics_TriggerEventObjImp_ReadShape.cpp
// FUNCTION: 0x00838CF0
void Physics::TriggerEventObjImp::ReadShape()
{
    unk10 = (Inner *)unk50->vf01();
    unk30 = unk50->vf01()->vf16();
    struct Out3
    {
        int a, b, c;
    } out1;
    Vec4 v1;
    if (unk50->vf01()->vf1D())
    {
        float *r = unk50->vf01()->vf3A(&out1);
        _mm_store_ps((float *)&unk20, *(__m128 *)ToNxVec3((float *)&v1, r));
    }
    else
    {
        unk20.x = 0.0f;
        unk20.y = 0.0f;
        unk20.z = 0.0f;
    }
    unk34 = *unk50->vf24(&v1);
    float *r2 = unk50->vf01()->vf0A(&out1);
    _mm_store_ps((float *)&unk40, *(__m128 *)ToNxVec3((float *)&v1, r2));
}

// From src/Physics/0x00838E80_Physics_TriggerEventObjImp_GetActorUserData.cpp
// FUNCTION: 0x00838E80
void *Physics::TriggerEventObjImp::GetActorUserData()
{
    if (unk10 != 0)
    {
        return unk10->unk4;
    }
    return 0;
}

Physics::TriggerEventObjImp *CreateTriggerEventObjImpForVerification()
{
    return new Physics::TriggerEventObjImp;
}
