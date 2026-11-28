#pragma once
#include "gfx/GFxVertex.h"

class GFxVertexInterface_XY16iCF32 : public GFxVertexInterface
{
  public:
    struct Vertex
    {
        SInt16 x;
        SInt16 y;
        UInt32 Color;
        UInt32 Factor;
    };

    virtual void InitVertex(GFxVertexType *vertexArg, Float xArg, Float yArg,
                            UInt32 colorArg); // 0x009E3350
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
    virtual void SetFactor(GFxVertexType *vertexArg,
                           UInt32 factorArg);           // 0x009E3390
    virtual UInt32 GetFactor(GFxVertexType *vertexArg); // 0x009E33A0
};
