#include "GFxVertexInterface_XY16iCF32.h"

GFxVertexInterface_XY16iCF32 instance;

// FUNCTION: 0x009E3290 GFxVertexInterface_XY16iCF32::GetXY

// FUNCTION: 0x009E3350
void GFxVertexInterface_XY16iCF32::InitVertex(GFxVertexType *vertexArg,
                                              Float xArg, Float yArg,
                                              UInt32 colorArg) {
  Vertex *pVar = reinterpret_cast<Vertex *>(vertexArg);
  pVar->x = (SInt16)xArg;
  pVar->y = (SInt16)yArg;
  pVar->Color = colorArg;
  pVar->Factor = 0;
}

// FUNCTION: 0x009E3380 GFxVertexInterface_XY16iCF32::SetColor

// FUNCTION: 0x009E3390
void GFxVertexInterface_XY16iCF32::SetFactor(GFxVertexType *vertexArg,
                                             UInt32 factorArg) {
  Vertex *pVar = reinterpret_cast<Vertex *>(vertexArg);
  pVar->Factor = factorArg;
}

// FUNCTION: 0x009E33A0
UInt32 GFxVertexInterface_XY16iCF32::GetFactor(GFxVertexType *vertexArg) {
  Vertex *pVar = reinterpret_cast<Vertex *>(vertexArg);
  return pVar->Factor;
}
