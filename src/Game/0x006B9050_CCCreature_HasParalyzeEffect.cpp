#include "EffectVectorStorage.h"
// Candidate for 0x006B9050 CCCreature::HasParalyzeEffect.

#include "EffectsHolder.h"  // verified class header (tools/adopt.py)
namespace std {

}



class CCCreature {
public:
    int pad0[0x70 / 4];
    EffectsHolder effects;   // 0x70
    bool HasParalyzeEffect();
};

// FUNCTION: 0x006B9050
bool CCCreature::HasParalyzeEffect()
{
    EffectVectorStorage<void*> effectList(0);
    effects.CollectMatchingEffects(&effectList, 8, -1, 0, -1, 0);
    int count;
    if (effectList._Myfirst == 0)
        count = 0;
    else
        count = ((char*)effectList._Mylast - (char*)effectList._Myfirst) >> 2;
    return (unsigned int)count >= 1;
}
