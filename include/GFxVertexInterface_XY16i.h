#pragma once
#include "gfx/GFxVertex.h"

class GFxVertexInterface_XY16i : public GFxVertexInterface
{
  public:
    struct Vertex
    {
        SInt16 x;
        SInt16 y;
    };

    virtual void InitVertex(GFxVertexType *vertexArg, Float xArg, Float yArg,
                            UInt32 colorArg); // 0x009E3230
    virtual void SetXY(GFxVertexType *vertexArg, Float xArg,
                       Float yArg); // 0x009E3260
    virtual void GetXY(GFxVertexType *vertexArg, Float *pxArg, Float *pyArg)
    {
        Vertex *pVar = reinterpret_cast<Vertex *>(vertexArg);
        *pxArg = (Float)pVar->x;
        *pyArg = (Float)pVar->y;
    }
};
