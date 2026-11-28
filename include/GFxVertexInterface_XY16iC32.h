#pragma once
#include "gfx/GFxVertex.h"
#include "gfx/GRenderer.h"

class GFxVertexInterface_XY16iC32 : public GFxVertexInterface
{
  public:
    typedef GRenderer::VertexXY16iC32 Vertex;

    virtual void InitVertex(GFxVertexType *vertexArg, Float xArg, Float yArg,
                            UInt32 colorArg); // 0x009E3320
    virtual void SetXY(GFxVertexType *vertexArg, Float xArg, Float yArg)
    {
        Vertex *pVar = reinterpret_cast<Vertex *>(vertexArg);
        pVar->x = (SInt16)xArg;
        pVar->y = (SInt16)yArg;
    }
    virtual void GetXY(GFxVertexType *vertexArg, Float *pxArg, Float *pyArg)
    {
        Vertex *pVar = reinterpret_cast<Vertex *>(vertexArg);
        *pxArg = (Float)pVar->x;
        *pyArg = (Float)pVar->y;
    }
    virtual void SetColor(GFxVertexType *vertexArg, UInt32 colorArg)
    {
        Vertex *pVar = reinterpret_cast<Vertex *>(vertexArg);
        pVar->Color = colorArg;
    }
    virtual UInt32 GetColor(GFxVertexType *vertexArg)
    {
        Vertex *pVar = reinterpret_cast<Vertex *>(vertexArg);
        return pVar->Color;
    }
};
