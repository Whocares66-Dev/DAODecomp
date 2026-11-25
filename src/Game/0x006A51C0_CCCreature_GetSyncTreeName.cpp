// Candidate for 0x006A51C0 CCCreature::GetSyncTreeName.

#include "CCCreature.h"
#include "ECBase/ECString.h"
#include "AppearanceCache.h"
#include "CAppearance.h"

extern AppearanceCache g_appearanceCache;
extern ECBase::ECString g_emptyString;

// FUNCTION: 0x006A51C0
bool CCCreature::GetSyncTreeName(ECBase::ECString* outName)
{
    CAppearance* a = appearance;
    bool result = false;
    if (a != 0)
    {
        AppearanceCache::AppearanceEntry* entry = (AppearanceCache::AppearanceEntry*)g_appearanceCache.GetEntry(a->appearanceType);
        *outName = entry->s60;
        result = outName->operator!=(&g_emptyString);
    }
    return result;
}