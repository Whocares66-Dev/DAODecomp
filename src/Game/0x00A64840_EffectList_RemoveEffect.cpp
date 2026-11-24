#include "ECBase/ECDynArray.h"


class CGameEffect {
public:
    virtual ~CGameEffect();
};

class EffectList {
public:
    void RemoveEffect(void** effect);
    CGameEffect* FindTopAnimationEffect();

    CGameEffect* topAnimationEffect;
    ECBase::ECDynArray<CGameEffect*> effects;
};

// FUNCTION: 0x00A64840
void EffectList::RemoveEffect(void** effect) {
    if (*effect != 0) {
        effects.RemoveValue(*(CGameEffect**)effect);
        if (topAnimationEffect == *effect) {
            topAnimationEffect = FindTopAnimationEffect();
        }
        if (*effect != 0) {
            delete (CGameEffect*)*effect;
            *effect = 0;
        }
    }
}
