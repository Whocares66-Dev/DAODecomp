#include <xstring>
#include "../../include/CCCreatureAppearance.h"
#include "TwoDimArrayCache.h"  // verified class header (tools/adopt.py)

#include "AppearanceCache.h"  // verified class header (tools/adopt.py)

// Keep the entry header's namespace-based dependencies separate from the
// class-based cache declarations and the standard library already included.
#include "TwoDimArrayCache/Entry.h"
namespace AppearanceEntryDeclarations {
#include "AppearanceCache/AppearanceEntry.h"  // verified class header (tools/adopt.py)
}

extern AppearanceCache g_appearanceCache;

// From src/Game/0x0071A210_CCCreatureAppearance_GetRestrictionGroup.cpp
// FUNCTION: 0x0071A210
unsigned int CCCreatureAppearance::GetRestrictionGroup()
{
    void* entry = reinterpret_cast<TwoDimArrayCache*>(&g_appearanceCache)->GetEntry(restrictionKey);
    return static_cast<AppearanceEntryDeclarations::AppearanceCache::AppearanceEntry*>(entry)->i9C.v;
}
