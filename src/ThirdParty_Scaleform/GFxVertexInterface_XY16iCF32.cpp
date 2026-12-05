#include "GFxVertexInterface_XY16iCF32.h"

// FUNCTION: 0x009E3290
void GFxVertexInterface_XY16iCF32::GetXY(GFxVertexType *vertexArg, Float *pxArg, Float *pyArg)
{
    Vertex *pVar = static_cast<Vertex *>(static_cast<void *>(vertexArg));
    *pxArg = (Float)pVar->x;
    *pyArg = (Float)pVar->y;
}

// FUNCTION: 0x009E3350
void GFxVertexInterface_XY16iCF32::InitVertex(GFxVertexType *vertexArg, Float xArg, Float yArg, UInt32 colorArg)
{
    Vertex *pVar = static_cast<Vertex *>(static_cast<void *>(vertexArg));
    pVar->x = (SInt16)xArg;
    pVar->y = (SInt16)yArg;
    pVar->Color = colorArg;
    pVar->Factor = 0;
}

// FUNCTION: 0x009E3380
void GFxVertexInterface_XY16iCF32::SetColor(GFxVertexType *vertexArg, UInt32 colorArg)
{
    Vertex *pVar = static_cast<Vertex *>(static_cast<void *>(vertexArg));
    pVar->Color = colorArg;
}

// FUNCTION: 0x009E3390
void GFxVertexInterface_XY16iCF32::SetFactor(GFxVertexType *vertexArg, UInt32 factorArg)
{
    Vertex *pVar = static_cast<Vertex *>(static_cast<void *>(vertexArg));
    pVar->Factor = factorArg;
}

// FUNCTION: 0x009E33A0
UInt32 GFxVertexInterface_XY16iCF32::GetFactor(GFxVertexType *vertexArg)
{
    Vertex *pVar = static_cast<Vertex *>(static_cast<void *>(vertexArg));
    return pVar->Factor;
}
