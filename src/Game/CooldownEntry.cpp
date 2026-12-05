// Kept separate from src/Game/CCCreatureStats.cpp (0x007199D0..0x0071F620):
// DAOrigins.exe inlines CooldownEntry::~CooldownEntry inside CooldownManager::DestroyEntries
// (0x0071C0C0) while calling 0x0071A280 out of line in CooldownManager::~CooldownManager,
// Remove, and Tick.
#include "PCH/GamePCH.h"
#include "CooldownEntry.h"
#include "CooldownManager.h"

// From src/Game/0x0071A280_CooldownEntry_CooldownEntry.cpp
// FUNCTION: 0x0071A280
__forceinline CooldownEntry::~CooldownEntry()
{
}

// From src/Game/0x0071C0C0_CooldownManager_DestroyEntries.cpp (the exe inlines ~CooldownEntry here only)
// FUNCTION: 0x0071C0C0
void CooldownManager::DestroyEntries()
{
    for (std::list<CooldownEntry *>::iterator p = known.begin(); p != known.end(); ++p)
    {
        delete *p;
    }
    known.clear();
}
