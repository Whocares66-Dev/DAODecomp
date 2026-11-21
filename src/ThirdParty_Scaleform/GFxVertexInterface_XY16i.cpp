#include "../../include/GFxVertexInterface_XY16i.h"

// From src/ThirdParty_Scaleform/0x009E3230_FUN_009E3230.cpp
// FUNCTION: 0x009E3230
void GFxVertexInterface_XY16i::vfunction2(short* out, float x, float y, int unused)
{
    out[0] = (short)x;
    out[1] = (short)y;
}
GFxVertexInterface_XY16i g_vertexInterfaceXY16i;

