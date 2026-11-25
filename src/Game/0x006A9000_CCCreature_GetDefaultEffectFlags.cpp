#include <xstring>
// Candidate for 0x006A9000 CCCreature::GetDefaultEffectFlags.

#include "TwoDimArrayCache.h"  // verified class header (tools/adopt.py)
#include "AppearanceCache.h"  // verified class header (tools/adopt.py)
#include "CAppearance.h"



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
        result = static_cast<AppearanceCache::AppearanceEntry*>(entry)->iA0.v;
    }
    return result;
}
