#include "GFxVertexInterface_XY16i.h"

// FUNCTION: 0x009E3260
void GFxVertexInterface_XY16i::SetXY(GFxVertexType* vertexArg, Float xArg, Float yArg)
{
    Vertex* pVar = reinterpret_cast<Vertex*>(vertexArg);
    pVar->x = (SInt16)xArg;
    pVar->y = (SInt16)yArg;
}
