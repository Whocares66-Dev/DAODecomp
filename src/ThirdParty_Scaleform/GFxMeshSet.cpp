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
#include "gfx/GFxEdgeAAGen.h"
#include "gfx/GTessellator.h"
#include "gfx/GCompoundShape.h"
#include "gfx/GFxRenderConfig.h"

// FUNCTION: 0x009D0C90 GPodBVector<GTessellator::TriangleType,10>::~GPodBVector

// FUNCTION: 0x009D0DF0 std::garray_base<GFxTexture9Grid>::reserve
template void GTL::garray_base<GFxTexture9Grid, GTL::garray<GFxTexture9Grid> >::reserve(UPInt);

// FUNCTION: 0x009D1930 std::garray::resize_impl
template void GTL::garray<GMatrix2D>::resize_impl(UPInt);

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

// FUNCTION: 0x009D3710
void GFxMeshSet::SetImgAdjustMatrices(const GTL::garray<GFxScale9GridInfo::ImgAdjust>& adjustments)
{
    if (!pImgAdjustMatrices)
        pImgAdjustMatrices = new GTL::garray<GRenderer::Matrix>;
    pImgAdjustMatrices->resize(adjustments.size());
    for (UPInt i = 0; i < adjustments.size(); ++i)
        (*pImgAdjustMatrices)[i] = adjustments[i].Matrix;
}

// FUNCTION: 0x009D3A40 std::garray<GFxCachedStroke>::resize_impl

// FUNCTION: 0x009D3B10
void GFxMeshSet::AddTessellatedShape(const GCompoundShape &shape,
                                     const GFxFillStyle* pfills,
                                     UPInt fillsNum,
                                     GFxDisplayContext* context,
                                     const GFxRenderConfig& rconfig)
{
    UInt            i, j;
    GTessellator    tess;
    MeshSubShape    subShape;

    subShape.Texture9GridIdx = ~0U;

    tess.SetFillRule(shape.IsNonZeroFill() ? GTessellator::FillNonZero : GTessellator::FillEvenOdd);

    tess.SetDirOptimization(true);
    tess.SetCoherenceOptimization(OptimizeTriangles);
    tess.SetMonotoneOptimization(OptimizeTriangles);
    tess.SetPilotTriangulation(OptimizeTriangles);

    tess.Monotonize(shape, 1);

    if (tess.GetNumVertices() > 0xFFFE)
    {
        return;
    }

    tess.SortMonotonesByStyle();

#ifndef GFC_NO_FXPLAYER_EDGEAA
    bool useEdgeAA = 0;
    bool hasVF_CF32 = rconfig.HasVertexFormat(GRenderer::Vertex_XY16iCF32);

    if (rconfig.IsUsingEdgeAA() && !EdgeAADisabled)
    {
        useEdgeAA = 1;
        if (AllowCxformAddAlpha && rconfig.HasCxformAddAlpha() && !hasVF_CF32)
            useEdgeAA = 0;
        else if (!rconfig.IsEdgeAATextured())
            for (i = 0; i < fillsNum; i++)
                if (pfills[i].GetType() != GFxFill_Solid)
                {
                    useEdgeAA = 0;
                    break;
                }
    }

    if (useEdgeAA)
    {
        useEdgeAA = 0;

        GFxEdgeAAGenerator aaGen(tess, pfills, fillsNum);
        GFxVertexArray     newVertices;
        UInt               meshCount = 0;

        aaGen.ProcessAndSortEdges(ScreenPixelSize * -0.5f, GEdgeAA::AA_AllEdges);

        if ((Vertices.GetSize() + aaGen.GetVertexCount()) <= 0xFFFE)
        {
            if (Vertices.GetFormat() != GRenderer::Vertex_None)
            {
                newVertices.SetFormat(Vertices.GetFormat());
            }
            else
            {
                GRenderer::VertexFormat vf = GRenderer::Vertex_XY16iC32;

                if (hasVF_CF32)
                {
                    if (AllowCxformAddAlpha)
                        vf = GRenderer::Vertex_XY16iCF32;
                    else
                    {
                        for (UPInt i = 0; i < fillsNum; i++)
                            if (pfills[i].GetType() != 0)
                            {
                                vf = GRenderer::Vertex_XY16iCF32;
                                break;
                            }
                    }

                    if (vf == GRenderer::Vertex_XY16iCF32)
                        AllowCxformAddAlpha = 1;
                }
                newVertices.SetFormat(vf);
            }

            if (!aaGen.IsUsingTextures() || (newVertices.GetFormat() == GRenderer::Vertex_XY16iC32))
            {
                Meshes.resize(Meshes.size() + 1);
                meshCount++;
                aaGen.GenerateSolidMesh(&newVertices, &Meshes.back(), ScaleMultiplier);
            }
            else
            {
                meshCount = aaGen.GenerateTexturedMeshes(&newVertices, &Meshes, ScaleMultiplier);
            }

            if (context)
            {
                UInt count = 0;
                for (count = 0; count < meshCount; count++)
                    context->AddTessTriangles(Meshes[Meshes.size() - 1 - count].GetTriangleCount());
            }

            if (Vertices.GetSize() + newVertices.GetSize() > 0xFFFE)
            {
                Meshes.resize(Meshes.size() - meshCount);
            }
            else
            {
                subShape.VertexStartIndex   = Vertices.GetSize();
                subShape.VertexCount        = newVertices.GetSize();
                subShape.MeshCount          = meshCount;

                if (Vertices.GetFormat() == GRenderer::Vertex_None)
                    Vertices.SetFormat(newVertices.GetFormat());
                Vertices.AppendVertices(newVertices);
                useEdgeAA = 1;
            }
        }
        else
        {
            EdgeAAFailed = 1;
        }
    }

    if (useEdgeAA)
        EdgeAA = 1;
#endif

    if (!IsUsingEdgeAA())
    {
        subShape.VertexStartIndex   = Vertices.GetSize();
        subShape.VertexCount        = tess.GetNumVertices();

        if (Vertices.GetFormat() == GRenderer::Vertex_None)
            Vertices.SetFormat(GRenderer::Vertex_XY16i);

        Vertices.Resize(subShape.VertexStartIndex + subShape.VertexCount);

        if (Vertices.GetSize() == subShape.VertexStartIndex + subShape.VertexCount)
        {
            for (i = 0, j = subShape.VertexStartIndex; i < subShape.VertexCount; i++, j++)
            {
                const GPointType& pt = tess.GetVertex(i);
                Vertices.GetVertexRef(j).InitVertex(pt.x * ScaleMultiplier, pt.y * ScaleMultiplier);
            }
        }
        else
        {
            return;
        }

        for (i = 0; i < tess.GetNumMonotones(); i++)
        {
            const GTessellator::MonotoneType& m = tess.GetMonotone(i);
            int style = (int)m.style - 1;

            tess.TriangulateMonotone(i);

            if ((i == 0) || ((int)Meshes.back().GetStyle() != style))
            {
                Meshes.resize(Meshes.size() + 1);
                subShape.MeshCount++;
            }

            Meshes.back().AddTriangles(style, tess);

            if (context)
                context->AddTessTriangles(tess.GetNumTriangles());
        }
    }

    GTL::garray<bool> pathsMatched;
    pathsMatched.resize(shape.GetNumPaths());
    for (i = 0; i < shape.GetNumPaths(); i++)
        pathsMatched[i] = 0;

    for (i = 0; i < shape.GetNumPaths(); i++)
    {
        if (pathsMatched[i])
            continue;
        const GCompoundShape::SPath& p = shape.GetPath(i);

        if (p.GetLineStyle() >= 0 && p.GetNumVertices() > 1)
        {
            Strokes.resize(Strokes.size() + 1);
            subShape.StrokeCount++;
            Strokes.back().SetEdgeAADisabled(EdgeAADisabled);
            Strokes.back().AddShapePathVertices(shape, i, ScaleMultiplier);

            for (j = i + 1; j < shape.GetNumPaths(); j++)
            {
                const GCompoundShape::SPath& p2 = shape.GetPath(j);
                if (p2.GetLineStyle() == p.GetLineStyle())
                {
                    pathsMatched[j] = 1;

                    if (p2.GetLineStyle() >= 0 && p2.GetNumVertices() > 1)
                    {
                        Strokes.back().AddShapePathVertices(shape, j, ScaleMultiplier);
                    }
                }
            }
        }
    }

    Shapes.push_back(subShape);
}

// FUNCTION: 0x009D4140
GFxMeshSet::GFxMeshSet(Float pixelSize, Float curveError, bool disableEdgeAA, bool optimizeTriangles)
{
    ScreenPixelSize = pixelSize;
    EdgeAADisabled = disableEdgeAA;
    PixelCurveError = curveError;
    EdgeAA = false;
    EdgeAAFailed = false;
    ScaleMultiplier = 1.0f;
    AllowCxformAddAlpha = false;
    Scale9GridKey = 0;
    ScaleMultiplierInv = 1.0f;
    pInstance = 0;
    pTexture9Grids = 0;
    pImgAdjustMatrices = 0;
    OptimizeTriangles = optimizeTriangles;
}

// FUNCTION: 0x009D41C0
GFxMeshSet::~GFxMeshSet()
{
    VerticesCache.ReleaseData(GRenderer::Cached_Vertex);
    if (Scale9GridKey)
        GMemory::Free(Scale9GridKey);
    delete pTexture9Grids;
    delete pImgAdjustMatrices;
}

// FUNCTION: 0x009D4280 GFxMeshSet::`scalar deleting destructor'
