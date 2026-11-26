#include "CreatureProperty.h"  // verified class header (tools/adopt.py)
#include "DerivedFunctionality.h"
#include "CDataArrays.h"

class CreaturePropertySimple : public CreatureProperty, public DerivedFunctionality {
public:
    float base;           // +0x4C
    float baseAsCleared;  // +0x50

    virtual void ClearModified();
};

__declspec(noinline) void CreatureProperty::ClearModified()
{
    minimumAsCleared = minimum;
    maximumAsCleared = maximum;
}

// best attempt, score 4 (0 = match), Claude Sonnet: Constructor bytes MATCH (0 bytes differ, score 4) when MarkStaticsInitialized is defined in the same TU as a NON-static member (__declspec(noinline), body touches a global): VC then knows ecx is preserved and skips the esi save. Static member or free function gives mov eax,ecx first (score 15); empty body gets inlined. Remaining: the callee body at 0x79F110 differs (checker compares it, 8-10 bytes); real body unknown. Tried g=1 (int, bool) and g|=1. Next: guess the real body (16-byte slot, ret-terminated, preserves ecx), or ask for a way to see 0x79F110 bytes.

class EffectsManager {
public:
    EffectsManager();
    void MarkStaticsInitialized();
    void** applyHandlers;
    void** removeHandlers;
};

extern int g_staticsInitialized;

__declspec(noinline) void EffectsManager::MarkStaticsInitialized()
{
    g_staticsInitialized |= 1;
}

class EffectMatcher {
public:
    int pad0[21];
    CDataArrays dataArrays;
    static bool __stdcall EngineFlagIs(EffectMatcher* self, int flagIndex);
};

// From src/Game/0x0079C450_CreaturePropertySimple_ClearModified.cpp
// FUNCTION: 0x0079C450
void CreaturePropertySimple::ClearModified()
{
    CreatureProperty::ClearModified();
    baseAsCleared = base;
}

// From src/Game/0x0079F120_EffectsManager_EffectsManager.cpp
// FUNCTION: 0x0079F120
EffectsManager::EffectsManager()
{
    MarkStaticsInitialized();
    applyHandlers = 0;
    removeHandlers = 0;
}

// From src/Game/0x0079F2E0_EffectMatcher_EngineFlagIs.cpp
// FUNCTION: 0x0079F2E0
bool __stdcall EffectMatcher::EngineFlagIs(EffectMatcher* self, int flagIndex)
{
    return self->dataArrays.GetFlag(flagIndex) == 1;
}
