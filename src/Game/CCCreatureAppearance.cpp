#include "../../include/CCCreatureAppearance.h"

class TwoDimArrayCache {
public:
    void* GetEntry(unsigned int key);
};

extern TwoDimArrayCache g_appearanceCache;

// From src/Game/0x0071A210_CCCreatureAppearance_GetRestrictionGroup.cpp
// FUNCTION: 0x0071A210
unsigned int CCCreatureAppearance::GetRestrictionGroup()
{
    void* entry = g_appearanceCache.GetEntry(restrictionKey);
    return *(unsigned int*)((char*)entry + 0x9c);
}
