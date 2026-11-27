// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxVertex.h"

void GFxVertexInterface::InitVertex(GFxVertexType *vertexArg, Float xArg,
                                    Float yArg, UInt32 colorArg) {
  GUNUSED4(vertexArg, xArg, yArg, colorArg);
}
void GFxVertexInterface::SetXY(GFxVertexType *vertexArg, Float xArg,
                               Float yArg) {
  GUNUSED3(vertexArg, xArg, yArg);
}
// FUNCTION: 0x009E3210
void GFxVertexInterface::GetXY(GFxVertexType *vertexArg, Float *pxArg,
                               Float *pyArg) {
  GUNUSED(vertexArg);
  *pxArg = 0.0f;
  *pyArg = 0.0f;
}
void GFxVertexInterface::SetColor(GFxVertexType *vertexArg, UInt32 colorArg) {
  GUNUSED2(vertexArg, colorArg);
}
void GFxVertexInterface::SetFactor(GFxVertexType *vertexArg, UInt32 factorArg) {
  GUNUSED2(vertexArg, factorArg);
}
UInt32 GFxVertexInterface::GetColor(GFxVertexType *vertexArg) {
  GUNUSED(vertexArg);
  return 0;
}
UInt32 GFxVertexInterface::GetFactor(GFxVertexType *vertexArg) {
  GUNUSED(vertexArg);
  return 0;
}
