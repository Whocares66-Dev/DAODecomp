#include "../../include/GFxMovieDataDefFileKeyInterface.h"

struct Holder {
    char pad0[0x10];
    int unk10;
};

unsigned __stdcall FUN_0090F0D0(const char* a, unsigned b, unsigned c);

// From src/ThirdParty_Scaleform/0x00917A10_FUN_00917A10.cpp
// FUNCTION: 0x00917A10
int __stdcall GFxMovieDataDefFileKeyInterface::FUN_00917A10(Holder* p)
{
    return p->unk10 + 0xc;
}

// From src/ThirdParty_Scaleform/0x00917A80_FUN_00917A80.cpp
// FUNCTION: 0x00917A80
unsigned GFxMovieDataDefFileKeyInterface::vfunction5(void* handle)
{
    KeyData* key = (KeyData*)handle;
    unsigned result = FUN_0090F0D0(key->bits->Data(), key->bits->Size(), 0x1505);
    unsigned value = key->x24 ^ key->x20 ^ key->x14;
    return (value >> 7) ^ key->x18 ^ value ^ result;
}

// From src/ThirdParty_Scaleform/0x00917AC0_FUN_00917AC0.cpp
// FUNCTION: 0x00917AC0
unsigned char GFxMovieDataDefFileKeyInterface::vfunction6(void* param_1, int* param_2)
{
    if (this != (GFxMovieDataDefFileKeyInterface*)*param_2)
        return false;
    return ((GFxMovieDataDefFileKeyInterface*)param_1)->FUN_00917A20(param_2[1]);
}

GFxMovieDataDefFileKeyInterface g_GFxMovieDataDefFileKeyInterface;

