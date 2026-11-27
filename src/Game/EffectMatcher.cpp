#include "EffectMatcherVector.h"
#include "CGameEffect.h"

// FUNCTION: 0x006953E0
bool __stdcall EffectMatcher::InvalidWordIs(CGameEffect* effect, int value)
{
    return effect->invalid == value;
}

// FUNCTION: 0x00695400
bool __stdcall EffectMatcher::DurationTypeIs(CGameEffect* effect, int type)
{
    return effect->durationType == type;
}

// FUNCTION: 0x00742D10
bool __stdcall EffectMatcher::VfxIs(CGameEffect* effect, int value)
{
    return effect->engineParams.GetInteger(2) == value;
}

// FUNCTION: 0x0079F2C0
bool __stdcall EffectMatcher::IsSync(CGameEffect* effect, int)
{
    return effect->IsSync() == true;
}

// FUNCTION: 0x0079F2E0
bool __stdcall EffectMatcher::EngineFlagIs(CGameEffect* effect, int flagIndex)
{
    return effect->engineParams.GetFlag(flagIndex) == 1;
}
