// Candidate for 0x006A8AA0 CCCreature::GetAppearanceHasTurnAttacks.

#include "CCCreature.h"
#include "AppearanceCache.h"
#include "CAppearance.h"

extern AppearanceCache g_appearanceCache;  // 0x00C0CB78

// FUNCTION: 0x006A8AA0
unsigned char CCCreature::GetAppearanceHasTurnAttacks()
{
    unsigned int key = appearance->appearanceType;
    void* p = g_appearanceCache.GetEntry(key);
    return static_cast<AppearanceCache::AppearanceEntry*>(p)->flag98.v;
}
