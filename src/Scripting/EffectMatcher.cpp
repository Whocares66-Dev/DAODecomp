#include "EffectMatcherVector.h"
#include "CGameEffect.h"

// FUNCTION: 0x006517B0
bool __stdcall EffectMatcher::IdIs(CGameEffect* effect, int value)
{
    return effect->id == value;
}

// FUNCTION: 0x006517D0
bool __stdcall EffectMatcher::CreatorIs(CGameEffect* effect, int value)
{
    return effect->creatorId == value;
}

// FUNCTION: 0x006517F0
bool __stdcall EffectMatcher::AbilityIs(CGameEffect* effect, int value)
{
    return effect->abilityId == value;
}

// FUNCTION: 0x00651810
bool __stdcall EffectMatcher::TypeIs(CGameEffect* effect, int value)
{
    return effect->effectType == value;
}

// FUNCTION: 0x00651830
bool __stdcall EffectMatcher::IgnoreDeathIs(CGameEffect* effect, int value)
{
    return effect->GetIgnoreDeath() == value;
}

// FUNCTION: 0x00651850
int __stdcall EffectMatcher::AbilityIsInjury(CGameEffect* effect, int)
{
    if (effect->abilityId > 500000 && effect->abilityId < 500100)
        return 1;
    return 0;
}
