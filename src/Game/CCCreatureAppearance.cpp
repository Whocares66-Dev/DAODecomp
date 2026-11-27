#include <xstring>
#include "CCCreatureAppearance.h"
#include "TwoDimArrayCache.h" // verified class header (tools/adopt.py)

#include "AppearanceCache.h" // verified class header (tools/adopt.py)

extern AppearanceCache g_appearanceCache;

// From src/Game/0x0071A210_CCCreatureAppearance_GetRestrictionGroup.cpp
// FUNCTION: 0x0071A210
unsigned int CCCreatureAppearance::GetRestrictionGroup() {
  void *entry = reinterpret_cast<TwoDimArrayCache *>(&g_appearanceCache)
                    ->GetEntry(restrictionKey);
  return static_cast<AppearanceCache::AppearanceEntry *>(entry)->i9C.v;
}
