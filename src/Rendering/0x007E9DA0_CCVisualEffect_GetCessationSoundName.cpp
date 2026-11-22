// Candidate for 0x007E9DA0 CCVisualEffect::GetCessationSoundName. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "TwoDimArrayCache.h"  // verified class header (tools/adopt.py)
// The cache header carries an older base with the same object layout.
#define TwoDimArrayCache VisualEffectCacheBase
#include "VisualEffectCache.h"  // verified class header (tools/adopt.py)
#undef TwoDimArrayCache

extern VisualEffectCache g_visualEffectCache; // 0x00C11978

class CCVisualEffect {
public:
    int pad0[0x44c / 4];
    int row; // +0x44C
    const void* GetCessationSoundName();
};

// FUNCTION: 0x007E9DA0
const void* CCVisualEffect::GetCessationSoundName()
{
    unsigned int key = (unsigned int)row;
    void* pvVar1 = reinterpret_cast<TwoDimArrayCache*>(&g_visualEffectCache)->GetEntry(key);
    return (const void*)((int)pvVar1 + 0x90);
}
