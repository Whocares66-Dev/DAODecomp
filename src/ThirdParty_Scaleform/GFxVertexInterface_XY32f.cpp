#include "../../include/GFxVertexInterface_XY32f.h"

// From src/ThirdParty_Scaleform/0x009E32C0_FUN_009E32C0.cpp
// FUNCTION: 0x009E32C0
void GFxVertexInterface_XY32f::vfunction2(float* out, float x, float y, float unused)
{
    out[0] = x;
    out[1] = y;
}

// From src/ThirdParty_Scaleform/0x009E32E0_FUN_009E32E0.cpp
// FUNCTION: 0x009E32E0
void GFxVertexInterface_XY32f::vfunction3(float* out, float x, float y)
{
    out[0] = x;
    out[1] = y;
}

// From src/ThirdParty_Scaleform/0x009E3300_FUN_009E3300.cpp
// FUNCTION: 0x009E3300
void GFxVertexInterface_XY32f::FUN_009E3300(const float* src, float* x, float* y)
{
    *x = src[0];
    *y = src[1];
}

GFxVertexInterface_XY32f g_vertexInterfaceXY32f;


