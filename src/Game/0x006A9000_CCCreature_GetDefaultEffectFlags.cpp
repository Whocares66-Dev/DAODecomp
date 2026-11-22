// Candidate for 0x006A9000 CCCreature::GetDefaultEffectFlags.

#include "TwoDimArrayCache.h"  // verified class header (tools/adopt.py)
// Isolate the cache header's older base declaration from the full cache API.
#define TwoDimArrayCache AppearanceCacheBase
#include "AppearanceCache.h"  // verified class header (tools/adopt.py)
#undef TwoDimArrayCache
// The entry header uses namespaces and its own standard-type declarations.
namespace AppearanceEntryDeclarations {
#include "AppearanceCache/AppearanceEntry.h"  // verified class header (tools/adopt.py)
}
class CAppearance {
public:
    int pad0[0x58 / 4];
    unsigned short appearanceType;   // 0x58
};


extern AppearanceCache g_appearanceCache;

class CCCreature {
public:
    int pad0[0x740 / 4];
    CAppearance * appearance;        // 0x740
    int GetDefaultEffectFlags();
};

// FUNCTION: 0x006A9000
int CCCreature::GetDefaultEffectFlags()
{
    CAppearance * a = appearance;
    int result = 0;
    if (a != 0) {
        void * entry = reinterpret_cast<TwoDimArrayCache*>(&g_appearanceCache)->GetEntry(a->appearanceType);
        result = static_cast<AppearanceEntryDeclarations::AppearanceCache::AppearanceEntry*>(entry)->iA0.v;
    }
    return result;
}
