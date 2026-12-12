#pragma once
#include "gfx/GFxVertex.h"
#include "gfx/GRenderer.h"

class GFxVertexInterface_XY16iCF32 : public GFxVertexInterface
{
  public:
    typedef GRenderer::VertexXY16iCF32 Vertex;

    virtual void InitVertex(GFxVertexType *vertex, Float x, Float y, UInt32 color); // 0x009E3350
    virtual void SetXY(GFxVertexType *vertex, Float x, Float y);
    virtual void GetXY(GFxVertexType *vertex, Float *px, Float *py); // 0x009E3290
    virtual void SetColor(GFxVertexType *vertex, UInt32 color);      // 0x009E3380
    virtual UInt32 GetColor(GFxVertexType *vertex);
    virtual void SetFactor(GFxVertexType *vertex, UInt32 factor); // 0x009E3390
    virtual UInt32 GetFactor(GFxVertexType *vertex);              // 0x009E33A0
};
