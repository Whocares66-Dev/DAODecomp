// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GRenderer.h"
#include "gfx/GImage.h"
#include "gfx/GFxStyles.h"
#include "gfx/GFxLog.h"
#include "gfx/GFxStream.h"
#include "gfx/GFxFontResource.h"
#include "gfx/GFxLoaderImpl.h"
#include "gfx/GFxPlayerImpl.h"
#include "gfx/GFxSprite.h"
#include "gfx/GFxImageResource.h"
#include "gfx/GFxLoadProcess.h"
#include "gfx/GFxDisplayContext.h"
#include "gfx/GFxMesh.h"
#include "gfx/GFxShape.h"
#include "gfx/GFxScale9Grid.h"
#include "gfx/GTessellator.h"

// FUNCTION: 0x009D09B0 GFxMesh::Display
void GFxMesh::Display(const GFxDisplayContext &dc, const GFxFillStyle *pfills, UInt fillsSize, UInt vertexStartIndex,
                      UInt vertexCount, Float scaleMultiplier, const GRenderer::Matrix *imgAdjustMatrices,
                      bool useEdgeAA)
{
    GRenderer *prenderer = dc.GetRenderer();
    if (TriangleIndices.size() > 0)
    {
        if (useEdgeAA)
        {
            GRenderer::FillTexture textures[3];
            const GRenderer::FillTexture *ptextures[3] = {0, 0, 0};
            if (fillsSize)
            {
                for (UInt i = 0; i < StyleCount; i++)
                {
                    const GRenderer::Matrix *m = imgAdjustMatrices ? &imgAdjustMatrices[Styles[i]] : 0;
                    if (Styles[i] != GFC_MAX_UINT &&
                        pfills[Styles[i]].GetFillTexture(&textures[i], dc, scaleMultiplier, m))
                        ptextures[i] = &textures[i];
                }
            }
            prenderer->FillStyleGouraud(FillType, ptextures[0], ptextures[1], ptextures[2]);
        }
        else if (fillsSize)
        {
            pfills[Styles[0]].Apply(dc, scaleMultiplier, imgAdjustMatrices ? &imgAdjustMatrices[Styles[0]] : 0);
        }
        GRenderer::CacheProvider cacheProvider(&TriangleIndicesCache);
        prenderer->SetIndexData(&TriangleIndices[0], (int)TriangleIndices.size(), GRenderer::Index_16, &cacheProvider);
        prenderer->DrawIndexedTriList(vertexStartIndex, 0, vertexCount, 0, (int)(TriangleIndices.size() / 3));
    }
}

// FUNCTION: 0x009D0CD0 std::garray_base::reserve
template void GTL::garray_base<UInt16, GTL::garray<UInt16> >::reserve(UPInt);

// FUNCTION: 0x009D1C40
GFxMesh::GFxMesh()
{
    StyleCount = 0;
    Styles[0] = (UInt)GFxPathConsts::Style_None;
    Styles[1] = (UInt)GFxPathConsts::Style_None;
    Styles[2] = (UInt)GFxPathConsts::Style_None;
    FillType = GRenderer::GFill_Color;
}

// Shared ICF stub (0x00423EE0).
void GFxMesh::SetGouraudFillType(GRenderer::GouraudFillType gft)
{
    FillType = gft;
}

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

// From src/ThirdParty_Scaleform/0x009D0730_FUN_009D0730.cpp
// FUNCTION: 0x009D0730
void GFxMesh::SetEdgeAAStyles(UInt count, UInt style0, UInt style1, UInt style2)
{
    StyleCount = count;
    Styles[0] = style0;
    Styles[1] = style1;
    Styles[2] = style2;
}

// From src/ThirdParty_Scaleform/0x009D1A40_FUN_009D1A40.cpp
// FUNCTION: 0x009D1A40
void GFxMesh::AddTriangles(UInt style, const GTessellator &sourceTess)
{
    UPInt baseIdx = TriangleIndices.size();
    if (baseIdx == 0)
    {
        Styles[0] = style;
        StyleCount = 1;
    }
    UInt numTris = sourceTess.GetNumTriangles();
    TriangleIndices.resize(baseIdx + numTris * 3);
    for (UInt i = 0; i < numTris; ++i)
    {
        const GTessellator::TriangleType &t = sourceTess.GetTriangle(i);
        TriangleIndices[baseIdx++] = (UInt16)t.v1;
        TriangleIndices[baseIdx++] = (UInt16)t.v2;
        TriangleIndices[baseIdx++] = (UInt16)t.v3;
    }
}
