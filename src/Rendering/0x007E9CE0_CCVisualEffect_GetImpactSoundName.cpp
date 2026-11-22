// Candidate for 0x007E9CE0 CCVisualEffect::GetImpactSoundName. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "TwoDimArrayCache.h"  // verified class header (tools/adopt.py)
// VisualEffectCache.h embeds a layout-only declaration of the cache base.
#define TwoDimArrayCache VisualEffectCacheBase
#include "VisualEffectCache.h"  // verified class header (tools/adopt.py)
#undef TwoDimArrayCache

extern VisualEffectCache g_visualEffectCache; // 0x00C11978

class CCVisualEffect {
public:
    int pad0[0x44c / 4];
    int row; // +0x44C
    const void* GetImpactSoundName();
};

// FUNCTION: 0x007E9CE0
const void* CCVisualEffect::GetImpactSoundName()
{
    unsigned int key = (unsigned int)row;
    void* pvVar1 = reinterpret_cast<TwoDimArrayCache&>(g_visualEffectCache).GetEntry(key);
    return (const void*)((int)pvVar1 + 0x6c);
}
