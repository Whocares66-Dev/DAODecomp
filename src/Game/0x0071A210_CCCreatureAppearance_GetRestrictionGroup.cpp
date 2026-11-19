// Candidate for 0x0071A210 CCCreatureAppearance::GetRestrictionGroup. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class TwoDimArrayCache {
public:
    void* GetEntry(unsigned int key);
};

extern TwoDimArrayCache g_appearanceCache;

class CCCreatureAppearance {
public:
    int pad0[0x58 / 4];
    unsigned short restrictionKey;
    unsigned int GetRestrictionGroup();
};

// FUNCTION: 0x0071A210
unsigned int CCCreatureAppearance::GetRestrictionGroup()
{
    void* entry = g_appearanceCache.GetEntry(restrictionKey);
    return *(unsigned int*)((char*)entry + 0x9c);
}
