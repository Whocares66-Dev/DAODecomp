#include "CreatureProperty.h"  // verified class header (tools/adopt.py)
#include "DerivedFunctionality.h"
#include "CGameEffect.h"

class CreaturePropertySimple : public CreatureProperty, public DerivedFunctionality {
public:
    float base;           // +0x4C
    float baseAsCleared;  // +0x50

    bool IsModified();
};

__declspec(noinline) bool CreatureProperty::IsModified()
{
    return minimum != minimumAsCleared || maximum != maximumAsCleared;
}

class EffectsManager {
public:
    static bool s_staticsInitialized;
    static void MarkStaticsInitialized();
};

class EffectMatcher {
public:
    static bool __stdcall IsSync(CGameEffect* effect, int value);
};

// From src/Game/0x0079C430_CreaturePropertySimple_IsModified.cpp
// FUNCTION: 0x0079C430
bool CreaturePropertySimple::IsModified()
{
    if (CreatureProperty::IsModified() || base != baseAsCleared)
        return true;
    return false;
}

// From src/Game/0x0079F110_EffectsManager_MarkStaticsInitialized.cpp
// FUNCTION: 0x0079F110
void EffectsManager::MarkStaticsInitialized()
{
    if (s_staticsInitialized != true) {
        s_staticsInitialized = true;
    }
}

// From src/Game/0x0079F2C0_EffectMatcher_IsSync.cpp
// FUNCTION: 0x0079F2C0
bool __stdcall EffectMatcher::IsSync(CGameEffect* effect, int value)
{
    return effect->IsSync() == true;
}
