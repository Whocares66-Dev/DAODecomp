#include "GFxVertexInterface_XY16i.h"

// FUNCTION: 0x009E3230
void GFxVertexInterface_XY16i::InitVertex(GFxVertexType *vertexArg, Float xArg,
                                          Float yArg, UInt32 colorArg) {
  GUNUSED(colorArg);
  Vertex *pVar = reinterpret_cast<Vertex *>(vertexArg);
  pVar->x = (SInt16)xArg;
  pVar->y = (SInt16)yArg;
}
GFxVertexInterface_XY16i g_vertexInterfaceXY16i;

// From src/ThirdParty_Scaleform/0x009E3260_FUN_009E3260.cpp
// FUNCTION: 0x009E3260
void GFxVertexInterface_XY16i::SetXY(GFxVertexType *vertexArg, Float xArg,
                                     Float yArg) {
  Vertex *pVar = reinterpret_cast<Vertex *>(vertexArg);
  pVar->x = (SInt16)xArg;
  pVar->y = (SInt16)yArg;
}
