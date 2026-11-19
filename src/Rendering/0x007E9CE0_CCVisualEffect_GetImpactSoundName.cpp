// Candidate for 0x007E9CE0 CCVisualEffect::GetImpactSoundName. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class TwoDimArrayCache {
public:
    void* GetEntry(unsigned int key); // 0x004E1140
};

extern TwoDimArrayCache g_visualEffectCache; // 0x00C11978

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
    void* pvVar1 = g_visualEffectCache.GetEntry(key);
    return (const void*)((int)pvVar1 + 0x6c);
}
