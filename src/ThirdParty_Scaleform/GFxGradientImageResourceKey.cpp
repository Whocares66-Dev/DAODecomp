#include "../../include/GFxGradientImageResourceKey.h"

// From src/ThirdParty_Scaleform/0x009CED40_FUN_009CED40.cpp
// FUNCTION: 0x009CED40
int GFxGradientImageResourceKey::vfunction4(int)
{
    return 3;
}

// From src/ThirdParty_Scaleform/0x009CED50_FUN_009CED50.cpp
// FUNCTION: 0x009CED50
void __stdcall GFxGradientImageResourceKey::FUN_009CED50(GFxGradientImageResourceKey* key)
{
    key->FUN_009CE260();
}

// From src/ThirdParty_Scaleform/0x009CED60_FUN_009CED60.cpp
// FUNCTION: 0x009CED60
unsigned char GFxGradientImageResourceKey::vfunction6(void* handle, int* keyPair)
{
    GFxGradientImageResourceValue* other = (GFxGradientImageResourceValue*)handle;
    GFxGradientImageResourceKeyPair* pair = (GFxGradientImageResourceKeyPair*)keyPair;
    if (this != pair->key) {
        return false;
    }
    return other->FUN_009CECB0(pair->value);
}

GFxGradientImageResourceKey g_GFxGradientImageResourceKey;

