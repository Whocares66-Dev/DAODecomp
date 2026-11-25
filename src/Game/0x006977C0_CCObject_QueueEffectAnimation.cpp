#include "CCObject.h"
#include "CGameEffect.h"
#include "EffectList.h"

// FUNCTION: 0x006977C0
void CCObject::QueueEffectAnimation(CGameEffect* effect)
{
    if (effectList == 0) {
        return;
    }
    CGameEffect* e = effectList->GetDword_0x0();
    bool bl;
    if (e != 0 && (bl = true, effect->durationType == 1) && effect->GetAnimationPriority() >= e->GetAnimationPriority()) {
    } else {
        bl = false;
    }
    int p = effect->GetAnimationPriority();
    if (p > 0) {
        if (HasCommandOfType(0x20) == 0 || bl) {
            QueueExecuteEffect(effect);
        }
    }
}
