#include "CRules.h"  // verified class header (tools/adopt.py)

extern CRules* g_rules;

#include "CGameEffect.h"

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
