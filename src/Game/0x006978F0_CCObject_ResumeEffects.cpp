#include "CCObject.h"
#include "EffectList.h"

// FUNCTION: 0x006978F0
void CCObject::ResumeEffects()
{
    ApplyAllEffects(0);
    ReplayEffectAnimation(0);
    if (effectList != 0) {
        CGameEffect* effect = effectList->GetDword_0x0();
        if (effect != 0) {
            QueueExecuteEffect(effect);
        }
    }
}
