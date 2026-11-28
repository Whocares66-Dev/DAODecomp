#pragma once
#include "gfx/GFxVertex.h"

class GFxVertexInterface_XY32f : public GFxVertexInterface
{
  public:
    struct Vertex
    {
        Float x;
        Float y;
    };

    virtual void InitVertex(GFxVertexType *vertexArg, Float xArg, Float yArg,
                            UInt32 colorArg); // 0x009E32C0
    virtual void SetXY(GFxVertexType *vertexArg, Float xArg,
                       Float yArg); // 0x009E32E0
    virtual void GetXY(GFxVertexType *vertexArg, Float *pxArg,
                       Float *pyArg); // 0x009E3300
};
