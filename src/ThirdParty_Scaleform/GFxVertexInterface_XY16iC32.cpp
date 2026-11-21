#include "../../include/GFxVertexInterface_XY16iC32.h"

// From src/ThirdParty_Scaleform/0x009E3320_FUN_009E3320.cpp
// FUNCTION: 0x009E3320
void GFxVertexInterface_XY16iC32::FUN_009E3320(VertexXY16iC32* vertex, float x, float y, unsigned color)
{
    vertex->x = (short)x;
    vertex->y = (short)y;
    vertex->color = color;
}
GFxVertexInterface_XY16iC32 g_vertexInterfaceXY16iC32;
