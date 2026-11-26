#include "SEffectsHolder.h"
#include "VisualEffectParams.h"
#include "Math/VectorUA4f.h"
#include "CGameEffect.h"
#include "CGameObject.h"
#include "CRules.h"  // verified class header (tools/adopt.py)

extern CRules* g_rules;


// The exe calls the folded getter 0x00A53690; defined here so the compiler knows it keeps ecx.
int CGameEffect::GetAnimation() { return animation; }

int CGameEffect::GetAnimationPriority()
{
    if (durationType == 6)
        return 999;
    if (GetAnimation() == 0 && effectType >= 12)
        return 0;
    return animationPriority;
}

// From src/Game/0x0079F4F0_CGameEffect_IsHolderCreator.cpp
// FUNCTION: 0x0079F4F0
bool SEffectsHolder::IsHolderCreator(CGameEffect* effect)
{
    int c = effect->creatorId;
    return c == (int)Get();
}

// From src/Game/0x0079F510_CGameEffect_SyncPartner.cpp
// FUNCTION: 0x0079F510
int SEffectsHolder::SyncPartner(CGameEffect* effect)
{
    if (!IsHolderCreator(effect))
        return effect->creatorId;
    return effect->GetObject(1);
}

// From src/Game/0x0079F540_CGameEffect_GetVisualParams.cpp
// FUNCTION: 0x0079F540
void CGameObject::GetVisualParams(CGameEffect* self, VisualEffectParams* param_2, int* param_3)
{
    CDataArrays* a = &self->engineParams;
    if (a->GetInteger(4) != 0) {
        float local[4];
        float w = 1.0f;
        void* t = ((Math::VectorUA4f*)local)->SetFromVector3W((const float*)a->GetVector(3), w);
        param_2->SetTint(t);
    }
    float s = a->GetFloat(3);
    param_2->scale = s;
    if (s < 0.000001f) {
        param_2->scale = 1.0f;
    }
    param_2->f0 = a->GetInteger(2);
    *param_3 = a->GetInteger(5);
}

// From src/Game/0x00A653D0_CGameEffect_IsSync.cpp
// FUNCTION: 0x00A653D0
bool CGameEffect::IsSync()
{
    float f;
    if (syncState != -1)
        return syncState == 1;
    syncState = 0;
    if (effectType == 7) {
        syncState = GetInteger(0) > 0;
    } else {
    int ability = abilityId;
    if (ability != 0) {
        if (GetAnimationPriority() > 0) {
            if (GetAnimation() != 0) {
                C2DASource* table = g_rules->gdaStore->FindTable(0x65);
                if (table != 0) {
                    if (table->GetFloatByRowId(ability, 0x414a699c, &f)) {
                        int nv;
                        if (f > 0.0f)
                            nv = 1;
                        else
                            nv = 0;
                        syncState = nv;
                    }
                }
            }
        }
    }
    }
    return syncState == 1;
}
