// Candidate for 0x007E9D80 CCVisualEffect::GetDurationSoundPitch. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "TwoDimArrayCache.h"  // verified class header (tools/adopt.py)
class VisualEffectCache : public TwoDimArrayCache {
public:
    virtual TwoDimArrayCache::Entry* CreateEntry();
};

extern VisualEffectCache g_visualEffectCache;

class CCVisualEffect {
public:
    int pad0[0x44C / 4];
    int row;
    float GetDurationSoundPitch();
};

// FUNCTION: 0x007E9D80
float CCVisualEffect::GetDurationSoundPitch()
{
    unsigned int key = row;
    void * entry = g_visualEffectCache.GetEntry(key);
    return *(float *)((char *)entry + 0x68);
}
