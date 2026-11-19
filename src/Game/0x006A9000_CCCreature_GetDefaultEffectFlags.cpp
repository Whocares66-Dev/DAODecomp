// Candidate for 0x006A9000 CCCreature::GetDefaultEffectFlags.

class CAppearance {
public:
    int pad0[0x58 / 4];
    unsigned short appearanceType;   // 0x58
};

class TwoDimArrayCache {
public:
    void * GetEntry(unsigned int key);
};

extern TwoDimArrayCache g_appearanceCache;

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
        void * entry = g_appearanceCache.GetEntry(a->appearanceType);
        result = *(int *)((char *)entry + 0xa0);
    }
    return result;
}
