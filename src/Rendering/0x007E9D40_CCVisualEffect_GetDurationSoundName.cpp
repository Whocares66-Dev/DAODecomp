// Candidate for 0x007E9D40 CCVisualEffect::GetDurationSoundName. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class TwoDimArrayCache {
public:
    void * GetEntry(unsigned int key);  // 0x004E1140
};

extern TwoDimArrayCache g_visualEffectCache;  // 0x00C11978

class CCVisualEffect {
public:
    int pad0[0x44C / 4];
    int row;  // +0x44C
    const void* GetDurationSoundName();
};

// FUNCTION: 0x007E9D40
const void* CCVisualEffect::GetDurationSoundName() {
    int r = this->row;
    char* p = (char*)g_visualEffectCache.GetEntry(r);
    return p + 0x48;
}
