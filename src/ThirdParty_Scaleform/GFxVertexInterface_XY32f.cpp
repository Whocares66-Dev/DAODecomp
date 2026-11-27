#include "GFxVertexInterface_XY32f.h"

// FUNCTION: 0x009E32C0
void GFxVertexInterface_XY32f::InitVertex(GFxVertexType *vertexArg, Float xArg,
                                          Float yArg, UInt32 colorArg) {
  GUNUSED(colorArg);
  Vertex *pVar = reinterpret_cast<Vertex *>(vertexArg);
  pVar->x = xArg;
  pVar->y = yArg;
}

// FUNCTION: 0x009E32E0
void GFxVertexInterface_XY32f::SetXY(GFxVertexType *vertexArg, Float xArg,
                                     Float yArg) {
  Vertex *pVar = reinterpret_cast<Vertex *>(vertexArg);
  pVar->x = xArg;
  pVar->y = yArg;
}

// FUNCTION: 0x009E3300
void GFxVertexInterface_XY32f::GetXY(GFxVertexType *vertexArg, Float *pxArg,
                                     Float *pyArg) {
  Vertex *pVar = reinterpret_cast<Vertex *>(vertexArg);
  *pxArg = pVar->x;
  *pyArg = pVar->y;
}

GFxVertexInterface_XY32f g_vertexInterfaceXY32f;
