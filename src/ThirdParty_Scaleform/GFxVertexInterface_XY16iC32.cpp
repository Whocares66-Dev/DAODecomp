#include "GFxVertexInterface_XY16iC32.h"

// FUNCTION: 0x009E3320
void GFxVertexInterface_XY16iC32::InitVertex(GFxVertexType *vertexArg, Float xArg, Float yArg, UInt32 colorArg)
{
    Vertex *pVar = static_cast<Vertex *>(static_cast<void *>(vertexArg));
    pVar->x = (SInt16)xArg;
    pVar->y = (SInt16)yArg;
    pVar->Color = colorArg;
}
