#ifndef INC_GFXEDGEAAGENERATOR_VERTEXCOLLECTOR_H
#define INC_GFXEDGEAAGENERATOR_VERTEXCOLLECTOR_H

#include "gfx/GFxVertex.h"
#include "gfx/GTLTypes.h"

struct GFxEdgeAAGenerator_VertexCollector
{
    GFxVertexArray &NewVertices;
    GTL::garray<UInt> UsedVertices;

    GFxEdgeAAGenerator_VertexCollector(GFxVertexArray *vertices, UInt count); // 0x009EC480
    UInt AssignFactor(UInt index, UInt32 factor);                             // 0x009EC340

    GFxVertexRef operator[](UInt index) const
    {
        return NewVertices[index];
    }
};

#endif
