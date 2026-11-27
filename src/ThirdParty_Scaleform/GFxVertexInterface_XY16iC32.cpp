#include "GFxVertexInterface_XY16iC32.h"

// FUNCTION: 0x009E3320
void GFxVertexInterface_XY16iC32::InitVertex(GFxVertexType *vertexArg,
                                             Float xArg, Float yArg,
                                             UInt32 colorArg) {
  Vertex *pVar = reinterpret_cast<Vertex *>(vertexArg);
  pVar->x = (SInt16)xArg;
  pVar->y = (SInt16)yArg;
  pVar->Color = colorArg;
}
GFxVertexInterface_XY16iC32 g_vertexInterfaceXY16iC32;
