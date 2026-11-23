#include "../../include/EC/Cutscene/Actor/ActionSnapToWalkmesh.h"

static __forceinline Vec4 operator+(const Vec4& a, const Vec4& b)
{
    Vec4 r;
    *(__m128*)&r = _mm_add_ps(*(const __m128*)&a, *(const __m128*)&b);
    return r;
}

static __forceinline Vec4 operator-(const Vec4& a, const Vec4& b)
{
    Vec4 r;
    *(__m128*)&r = _mm_sub_ps(*(const __m128*)&a, *(const __m128*)&b);
    return r;
}

static __forceinline void Place(EC::Cutscene::Actor* a, const Vec4& v, int flag)
{
    a->SetStagePlace(&v, flag);
}

// From src/Conversation/0x007DCD30_EC_Cutscene_Actor_ActionSnapToWalkmesh_ActionSnapToWalkmesh.cpp
// FUNCTION: 0x007DCD30
EC::Cutscene::Actor::ActionSnapToWalkmesh::ActionSnapToWalkmesh(void* gffStruct, void* actor)
    : EC::Cutscene::Actor::Action(static_cast<Gff4::StructReader*>(gffStruct), static_cast<Actor*>(actor))
{
}

// From src/Conversation/0x007DCD50_EC_Cutscene_Actor_ActionSnapToWalkmesh_Update.cpp
// FUNCTION: 0x007DCD50
void EC::Cutscene::Actor::ActionSnapToWalkmesh::Update(float dt, float tLocal)
{
    Vec4 base, stage, delta;
    {
        Vec4 pos = actor->GetPosition();
        if (!actor->SnapToWalkmesh(&pos.x))
            return;

        base.x = actor->basePosition.x;
        base.y = actor->basePosition.y;
        base.z = actor->basePosition.z;
        actor->GetStageLocalPosition(&stage.x);
        delta = pos - actor->GetPosition();
    }

    Place(actor, base + delta, 1);
    Place(actor, stage + delta, 0);
}
