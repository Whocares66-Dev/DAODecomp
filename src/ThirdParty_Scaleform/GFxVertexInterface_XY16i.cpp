#include "GFxVertexInterface_XY16i.h"

// FUNCTION: 0x009E3230
void GFxVertexInterface_XY16i::InitVertex(GFxVertexType *vertexArg, Float xArg, Float yArg, UInt32 colorArg)
{
    GUNUSED(colorArg);
    Vertex *pVar = static_cast<Vertex *>(static_cast<void *>(vertexArg));
    pVar->x = (SInt16)xArg;
    pVar->y = (SInt16)yArg;
}

// From src/ThirdParty_Scaleform/0x009E3260_FUN_009E3260.cpp
// FUNCTION: 0x009E3260
void GFxVertexInterface_XY16i::SetXY(GFxVertexType *vertexArg, Float xArg, Float yArg)
{
    Vertex *pVar = static_cast<Vertex *>(static_cast<void *>(vertexArg));
    pVar->x = (SInt16)xArg;
    pVar->y = (SInt16)yArg;
}
