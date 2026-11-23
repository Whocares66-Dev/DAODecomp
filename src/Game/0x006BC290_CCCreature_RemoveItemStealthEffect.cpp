// Candidate for 0x006BC290 CCCreature::RemoveItemStealthEffect.

#include "EffectMatcherVector.h"
#include "EffectsHolder.h"  // verified class header (tools/adopt.py)
class CCCreature {
public:
    char pad0[0x70];
    EffectsHolder effects;   // 0x070
    static void RemoveItemStealthEffect(void* item);
};

// FUNCTION: 0x006BC290
void CCCreature::RemoveItemStealthEffect(void* item)
{
    EffectMatcherVector matchers(0);
    EffectMatcher matcher;
    matcher.fn = (void*)&EffectMatcher::DurationTypeIs;
    matcher.arg = 4;
    matcher.flag = 0;
    matchers.PushBack(&matcher);
    matcher.fn = (void*)&EffectMatcher::AbilityIs;
    matcher.arg = 0x186eb;
    matcher.flag = 0;
    matchers.PushBack(&matcher);
    CCCreature* c = (CCCreature*)item;
    c->effects.immediate = 1;
    c->effects.RemoveMatchingEffects(&matchers, true);
    c->effects.immediate = 0;
}
