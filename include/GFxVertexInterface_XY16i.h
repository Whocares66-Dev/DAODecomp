#pragma once
#include "gfx/GFxVertex.h"
#include "gfx/GRenderer.h"

class GFxVertexInterface_XY16i : public GFxVertexInterface
{
  public:
    typedef GRenderer::VertexXY16i Vertex;

    virtual void InitVertex(GFxVertexType *vertex, Float x, Float y, UInt32 color); // 0x009E3230
    virtual void SetXY(GFxVertexType *vertex, Float x, Float y);                    // 0x009E3260
    virtual void GetXY(GFxVertexType *vertex, Float *px, Float *py);
};
