#include "GFxVertexInterface_XY32f.h"

// FUNCTION: 0x009E32C0
void GFxVertexInterface_XY32f::InitVertex(GFxVertexType *vertexArg, Float xArg, Float yArg, UInt32 colorArg)
{
    GUNUSED(colorArg);
    Vertex *pVar = static_cast<Vertex *>(static_cast<void *>(vertexArg));
    pVar->x = xArg;
    pVar->y = yArg;
}

// FUNCTION: 0x009E32E0
void GFxVertexInterface_XY32f::SetXY(GFxVertexType *vertexArg, Float xArg, Float yArg)
{
    Vertex *pVar = static_cast<Vertex *>(static_cast<void *>(vertexArg));
    pVar->x = xArg;
    pVar->y = yArg;
}

// FUNCTION: 0x009E3300
void GFxVertexInterface_XY32f::GetXY(GFxVertexType *vertexArg, Float *pxArg, Float *pyArg)
{
    Vertex *pVar = static_cast<Vertex *>(static_cast<void *>(vertexArg));
    *pxArg = pVar->x;
    *pyArg = pVar->y;
}
