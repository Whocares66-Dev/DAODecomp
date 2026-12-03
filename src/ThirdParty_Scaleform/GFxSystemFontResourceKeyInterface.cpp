#include "gfx/GFxSystemFontResourceKey.h"

unsigned __stdcall FUN_0090F100(unsigned a, unsigned b, unsigned c);

// From src/ThirdParty_Scaleform/0x0095EB70_FUN_0095EB70.cpp
// FUNCTION: 0x0095EB70
size_t GFxSystemFontResourceKeyInterface::GetHashCode(GFxResourceKey::KeyHandle hdata) const
{
    unsigned param_1 = (unsigned)hdata;
    unsigned mask = **(unsigned **)(param_1 + 0x14) & 0x7fffffff;
    unsigned *p = *(unsigned **)(param_1 + 0x14);
    unsigned *q = p + 3;
    unsigned value = FUN_0090F100((unsigned)q, mask, 0x1505);
    unsigned x = *(unsigned *)(param_1 + 0x10);
    return (x >> 7) ^ *(unsigned *)(param_1 + 0x18) ^ x ^ value;
}

// From src/ThirdParty_Scaleform/0x0095EBB0_FUN_0095EBB0.cpp
// FUNCTION: 0x0095EBB0
bool GFxSystemFontResourceKeyInterface::KeyEquals(GFxResourceKey::KeyHandle hdata, const GFxResourceKey &other)
{
    GFxSystemFontResourceKey *param1 = (GFxSystemFontResourceKey *)hdata;
    if (this != other.GetKeyInterface())
        return false;
    return *param1 == *(GFxSystemFontResourceKey *)other.GetKeyData();
}
GFxSystemFontResourceKeyInterface g_GFxSystemFontResourceKeyInterface;
