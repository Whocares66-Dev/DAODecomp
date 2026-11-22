// Candidate for 0x007E9D20 CCVisualEffect::GetImpactSoundPitch. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include <windows.h>
#include "TwoDimArrayCache.h"  // verified class header (tools/adopt.py)
// The cache header carries an older base with the same object layout.
#define TwoDimArrayCache VisualEffectCacheBase
#include "VisualEffectCache.h"  // verified class header (tools/adopt.py)
#undef TwoDimArrayCache

// Isolate the entry header's namespace declarations from the cache classes
// and the standard library already included by TwoDimArrayCache.h.
namespace VisualEffectEntryDeclarations {
#include "VisualEffectCache/VisualEffectEntry.h"  // verified class header (tools/adopt.py)
}

extern VisualEffectCache g_visualEffectCache; // 0x00C11978

class CCVisualEffect {
public:
    int pad0[0x44c / 4];
    int row; // +0x44C
    float GetImpactSoundPitch();
};

// FUNCTION: 0x007E9D20
float CCVisualEffect::GetImpactSoundPitch()
{
    unsigned int key = (unsigned int)row;
    VisualEffectEntryDeclarations::VisualEffectCache::VisualEffectEntry* entry =
        static_cast<VisualEffectEntryDeclarations::VisualEffectCache::VisualEffectEntry*>(
            reinterpret_cast<TwoDimArrayCache*>(&g_visualEffectCache)->GetEntry(key));
    return entry->impactSoundPitch;
}
