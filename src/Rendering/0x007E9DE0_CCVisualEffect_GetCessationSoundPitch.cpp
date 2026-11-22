// Candidate for 0x007E9DE0 CCVisualEffect::GetCessationSoundPitch. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "TwoDimArrayCache.h"  // verified class header (tools/adopt.py)
// This header carries a separate, layout-compatible base declaration.
#define TwoDimArrayCache VisualEffectCacheBase
#include "VisualEffectCache.h"  // verified class header (tools/adopt.py)
#undef TwoDimArrayCache

extern VisualEffectCache g_visualEffectCache; // 0x00C11978

class CCVisualEffect {
public:
    int pad0[0x44c / 4];
    int row; // +0x44C
    float GetCessationSoundPitch();
};

// FUNCTION: 0x007E9DE0
float CCVisualEffect::GetCessationSoundPitch()
{
    int r = row;
    void* pvVar1 = reinterpret_cast<TwoDimArrayCache&>(g_visualEffectCache).GetEntry((unsigned int)r);
    return *(float*)((char*)pvVar1 + 0xb0);
}
