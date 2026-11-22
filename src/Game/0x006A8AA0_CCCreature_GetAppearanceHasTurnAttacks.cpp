// Candidate for 0x006A8AA0 CCCreature::GetAppearanceHasTurnAttacks.

#include "TwoDimArrayCache.h"  // verified class header (tools/adopt.py)
class AppearanceCache;
extern AppearanceCache g_appearanceCache;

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
    void* p = reinterpret_cast<TwoDimArrayCache*>(&g_appearanceCache)->GetEntry(key);
    return *(bool*)((char*)p + 0x98);
}
