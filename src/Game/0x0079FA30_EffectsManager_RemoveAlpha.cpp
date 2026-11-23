#include "SEffectsHolder.h"
#include "EffectsManager.h"

// FUNCTION: 0x0079FA30
int EffectsManager::RemoveAlpha(SEffectsHolder* holder, CGameEffect* effect)
{
    int excludedId = -1;
    if (effect != 0) {
        excludedId = effect->id;
    }
    float alpha = GetEffectFloatProduct(holder, 10, 1.0f, excludedId);
    holder->SetFadeScale(alpha);
    return 1;
}
