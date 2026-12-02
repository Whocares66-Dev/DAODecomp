#include "CooldownEntry.h"

// From src/Game/0x0071A280_CooldownEntry_CooldownEntry.cpp
// FUNCTION: 0x0071A280
__forceinline CooldownEntry::~CooldownEntry()
{
}

// From src/Game/0x0071A8F0_CooldownEntry_CooldownEntry.cpp
// FUNCTION: 0x0071A8F0
CooldownEntry::CooldownEntry(int id, ECBase::ECString *tag, float duration)
    : abilityId(id), tag(*tag), duration(duration), timeLeft(0.0f), fractionLeft(0.0f)
{
}

#include "CooldownManager.h"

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
