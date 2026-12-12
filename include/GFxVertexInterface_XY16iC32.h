#pragma once
#include "gfx/GFxVertex.h"
#include "gfx/GRenderer.h"

class GFxVertexInterface_XY16iC32 : public GFxVertexInterface
{
  public:
    typedef GRenderer::VertexXY16iC32 Vertex;

    virtual void InitVertex(GFxVertexType *vertex, Float x, Float y, UInt32 color); // 0x009E3320
    virtual void SetXY(GFxVertexType *vertex, Float x, Float y);
    virtual void GetXY(GFxVertexType *vertex, Float *px, Float *py);
    virtual void SetColor(GFxVertexType *vertex, UInt32 color);
    virtual UInt32 GetColor(GFxVertexType *vertex);
};
