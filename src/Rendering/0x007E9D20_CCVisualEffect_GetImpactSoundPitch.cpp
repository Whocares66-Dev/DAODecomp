// Candidate for 0x007E9D20 CCVisualEffect::GetImpactSoundPitch. Check: python tools/daocheck.py <this file>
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
    float GetImpactSoundPitch();
};

// FUNCTION: 0x007E9D20
float CCVisualEffect::GetImpactSoundPitch()
{
    unsigned int key = (unsigned int)row;
    void* pvVar1 = g_visualEffectCache.GetEntry(key);
    return *(float*)((char*)pvVar1 + 0x8c);
}
