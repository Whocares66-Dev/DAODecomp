#include "EffectMatcherVector.h"
#include "CGameEffect.h"

// FUNCTION: 0x006953E0
bool __stdcall EffectMatcher::InvalidWordIs(CGameEffect *effect, int value)
{
    return effect->invalid == value;
}

// FUNCTION: 0x00695400
bool __stdcall EffectMatcher::DurationTypeIs(CGameEffect *effect, int type)
{
    return effect->durationType == type;
}
