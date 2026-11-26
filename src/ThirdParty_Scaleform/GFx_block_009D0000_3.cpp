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

// From src/ThirdParty_Scaleform/0x009D06B0_FUN_009D06B0.cpp
// FUNCTION: 0x009D06B0 GFxFillStyle::Apply
void GFxFillStyle::Apply(const GFxDisplayContext& dcArg,
Float scaleMultiplierArg,
const GRenderer::Matrix* s9gImgAdjustArg) const
{
    GRenderer *rendererVar = dcArg.GetRenderer();

    if (Type == GFxFill_Solid)
    {

        rendererVar->FillStyleColor(GColor(RawColor));
    }
    else
    {
        GRenderer::FillTexture ftVar;
        ftVar.pTexture = 0;

        GetFillTexture(&ftVar, dcArg, scaleMultiplierArg, s9gImgAdjustArg);
        if (ftVar.pTexture)
        rendererVar->FillStyleBitmap(&ftVar);

    }
}

// From src/ThirdParty_Scaleform/0x009D09B0_FUN_009D09B0.cpp
// FUNCTION: 0x009D09B0 GFxMesh::Display
void GFxMesh::Display(const GFxDisplayContext& dc,
const GFxFillStyle* pfills, UInt fillsSize,
UInt vertexStartIndex, UInt vertexCount, Float scaleMultiplier,
const GRenderer::Matrix* imgAdjustMatrices,
bool useEdgeAA)
{
    GRenderer* prenderer = dc.GetRenderer();
    if (TriangleIndices.size() > 0)
    {
        if (useEdgeAA)
        {
            GRenderer::FillTexture textures[3];
            const GRenderer::FillTexture* ptextures[3] = {0, 0, 0};
            if (fillsSize)
            {
                for (UInt i = 0; i < StyleCount; i++)
                {
                    const GRenderer::Matrix* m = imgAdjustMatrices ? &imgAdjustMatrices[Styles[i]] : 0;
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

// From src/ThirdParty_Scaleform/0x009D33E0_FUN_009D33E0.cpp
// FUNCTION: 0x009D33E0 GFxMeshSet::Display
void GFxMeshSet::Display(GFxDisplayParams& params, bool scale9Grid)
{
    GRenderer* prenderer = params.Context.GetRenderer();
    GRenderer::Matrix mat(params.Mat);
    mat.PrependScaling(ScaleMultiplierInv);
    prenderer->SetCxform(params.Cx);

    bool canBlend = false;
    if (params.Blend > GRenderer::Blend_Layer)
        canBlend = true;
    if (!canBlend && params.Cx.M_[3][0] < 0.996999979019165)
        canBlend = true;

    Float offset = 5.0 / params.Context.PixelScale;
    bool dirty = true;
    UInt i = 0;
    UInt meshIndex = 0, strokeIndex = 0;
    UInt j;
    for (; i < Shapes.size(); ++i)
    {
        if (Shapes[i].Texture9GridIdx != ~0u)
        {
            GFxTexture9Grid& t9g = (*pTexture9Grids)[Shapes[i].Texture9GridIdx];
            t9g.Display(params.Context, params.pFillStyles[t9g.FillStyleIdx], mat);
            dirty = true;
        }
        else
        {
            if (dirty)
            {
                GRenderer::CacheProvider vcp(&VerticesCache);
                if (Vertices.GetSize())
                    Vertices.ApplyToRenderer(prenderer, &vcp);
                else if (prenderer == VerticesCache.GetRenderer())
                    prenderer->SetVertexData(0, 0, GRenderer::Vertex_None, &vcp);
                prenderer->SetMatrix(mat);
                dirty = false;
            }
            const GRenderer::Matrix* imgAdjust = 0;
            if (pImgAdjustMatrices)
                imgAdjust = &(*pImgAdjustMatrices)[0];
            for (j = 0; j < Shapes[i].MeshCount && meshIndex < Meshes.size(); ++j, ++meshIndex)
                Meshes[meshIndex].Display(params.Context, params.FillStylesNum ? params.pFillStyles : 0, params.FillStylesNum,
                    Shapes[i].VertexStartIndex, Shapes[i].VertexCount, ScaleMultiplierInv, imgAdjust, EdgeAA);
            if (Shapes[i].StrokeCount)
            {
                GRenderer::Matrix strokeMat(mat);
                strokeMat.M_[0][2] += offset;
                strokeMat.M_[1][2] += offset;
                prenderer->SetMatrix(strokeMat);
                const bool cxformAddAlpha = AllowCxformAddAlpha || params.Cx.M_[3][1] > 0.0f;
                for (j = 0; j < Shapes[i].StrokeCount && strokeIndex < Strokes.size(); ++j, ++strokeIndex)
                    Strokes[strokeIndex].Display(params.Context, params.pLineStyles[Strokes[strokeIndex].GetStyle()],
                        params.Mat, ScaleMultiplier, PixelCurveError, cxformAddAlpha, canBlend, scale9Grid);
                dirty = true;
            }
        }
    }
    prenderer->SetVertexData(0, 0, GRenderer::Vertex_None);
    prenderer->SetIndexData(0, 0, GRenderer::Index_None);
}
