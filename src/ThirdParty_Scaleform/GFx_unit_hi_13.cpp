#include "gfx/GFxMesh.h"

// FUNCTION: 0x009D1AE0
void GFxMesh::Clear()
{
    TriangleIndicesCache.ReleaseData(GRenderer::Cached_Index);
    TriangleIndices.clear();
    StyleCount = 0;
    FillType = GRenderer::GFill_Color;
    Styles[0] = ~0u;
    Styles[1] = ~0u;
    Styles[2] = ~0u;
}
