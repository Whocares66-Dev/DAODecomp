// Candidate for 0x006A8AA0 CCCreature::GetAppearanceHasTurnAttacks.

class TwoDimArrayCache {
public:
    void * GetEntry(unsigned int key);
};

extern TwoDimArrayCache g_appearanceCache;

class CAppearance {
public:
    int pad0[0x58 / 4];
    unsigned short appearanceType;  // 0x58
};

class CCCreature {
public:
    int pad0[0x7B0 / 4];
    CAppearance* appearance;  // 0x7B0
    bool GetAppearanceHasTurnAttacks();
};

// FUNCTION: 0x006A8AA0
bool CCCreature::GetAppearanceHasTurnAttacks()
{
    unsigned int key = appearance->appearanceType;
    void* p = g_appearanceCache.GetEntry(key);
    return *(bool*)((char*)p + 0x98);
}
