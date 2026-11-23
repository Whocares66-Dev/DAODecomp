// Candidate for 0x006BBF10 CCCreature::RemoveItemGhostEffect.

#include "EffectMatcherVector.h"
#include "EffectsHolder.h"  // verified class header (tools/adopt.py)
class CCCreature {
public:
    char pad0[0x70];
    EffectsHolder effects;   // 0x70
    static void RemoveItemGhostEffect(void* item);
};

// FUNCTION: 0x006BBF10
void CCCreature::RemoveItemGhostEffect(void* item)
{
    CCCreature* self = (CCCreature*)item;
    EffectMatcherVector matchers(0);
    EffectMatcher m;
    m.fn = (void*)&EffectMatcher::DurationTypeIs;
    m.arg = 4;
    m.flag = 0;
    matchers.PushBack(&m);
    m.fn = (void*)&EffectMatcher::AbilityIs;
    m.arg = 0x249f4;
    m.flag = 0;
    matchers.PushBack(&m);
    self->effects.immediate = 1;
    self->effects.RemoveMatchingEffects(&matchers, true);
    self->effects.immediate = 0;
}
