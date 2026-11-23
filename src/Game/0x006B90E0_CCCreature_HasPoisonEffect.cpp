#include "EffectVectorStorage.h"
// Candidate for 0x006B90E0 CCCreature::HasPoisonEffect.

#include "EffectsHolder.h"  // verified class header (tools/adopt.py)
namespace std {

}



class CCCreature {
public:
    int pad0[0x70 / 4];
    EffectsHolder effects;  // 0x070
    bool HasPoisonEffect();
};

// FUNCTION: 0x006B90E0
bool CCCreature::HasPoisonEffect()
{
    EffectVectorStorage<void*> list(0);
    effects.CollectMatchingEffects(&list, 0x401, -1, 0, -1, 0);
    unsigned int n;
    if (list._Myfirst == 0)
        n = 0;
    else
        n = (int)((char*)list._Mylast - (char*)list._Myfirst) >> 2;
    return n >= 1;
}
