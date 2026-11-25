// Candidate for 0x0071C660 CooldownManager::CooldownManager.

#include "Core/ListQueue.h"
#include "CooldownManager.h"


class CCCreatureStats;
struct CooldownEntry;


// FUNCTION: 0x0071C660
CooldownManager::CooldownManager(CCCreatureStats* s)
    : known(0), running(0), stats(s)
{
}

