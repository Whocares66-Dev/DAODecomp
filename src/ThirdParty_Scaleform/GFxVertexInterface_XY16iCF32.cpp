#include "../../include/GFxVertexInterface_XY16iCF32.h"

GFxVertexInterface_XY16iCF32 instance;

// From src/ThirdParty_Scaleform/0x009E3350_FUN_009E3350.cpp
// FUNCTION: 0x009E3350
void GFxVertexInterface_XY16iCF32::vfunction2(short* out, float x, float y, unsigned value)
{
    out[0] = (short)x;
    out[1] = (short)y;
    *(unsigned*)(out + 2) = value;
    *(unsigned*)(out + 4) = 0;
}

// From src/ThirdParty_Scaleform/0x009E3390_FUN_009E3390.cpp
// FUNCTION: 0x009E3390
void __stdcall GFxVertexInterface_XY16iCF32::FUN_009E3390(GFxVertexInterface_XY16iCF32* param_1, int param_2)
{
    param_1->unk8 = param_2;
}

// From src/ThirdParty_Scaleform/0x009E33A0_FUN_009E33A0.cpp
// FUNCTION: 0x009E33A0
int __stdcall GFxVertexInterface_XY16iCF32::FUN_009E33A0(VertexData* data) {
    return data->value;
}

