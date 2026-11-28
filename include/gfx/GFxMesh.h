#ifndef INC_GFXMESH_H
#define INC_GFXMESH_H

#include "GFxStyles.h"
#include "GFxVertex.h"
#include "GStroker.h"
#include "GStrokerAA.h"
#include "GFxScale9Grid.h"
#include "GFxDisplayContext.h"

class GFxMesh;
class GFxCachedStroke;
class GFxMeshSet;

class GFxCharacter;
class GFxStream;
class GFxShapeCharacterDef;
class GCompoundShape;
class GTessellator;
struct GFxDisplayParams;

class GFxMesh : public GNewOverrideBase
{
  public:
    GFxMesh();

    GINLINE ~GFxMesh()
    {
        TriangleIndicesCache.ReleaseData(GRenderer::Cached_Index);
    }

    void AddTriangles(UInt style, const GTessellator &sourceTess);

#ifndef GFC_NO_FXPLAYER_EDGEAA

    void SetEdgeAAStyles(UInt count, UInt style0, UInt style1, UInt style2);
    void SetGouraudFillType(GRenderer::GouraudFillType gft);
#endif

    void AddTriangle(UInt16 v1Arg, UInt16 v2Arg, UInt16 v3Arg)
    {
        TriangleIndices.push_back(v1Arg);
        TriangleIndices.push_back(v2Arg);
        TriangleIndices.push_back(v3Arg);
    }

    void Clear();

    void Display(const GFxDisplayContext &dc, const GFxFillStyle *pfills, UInt fillsSize, UInt vertexStartIndex,
                 UInt vertexCount, Float scaleMultiplier, const GRenderer::Matrix *imgAdjustMatrices, bool useEdgeAA);

    UInt GetTriangleCount() const
    {
        return (UInt)(TriangleIndices.size() / 3);
    }

    UInt GetStyle() const
    {
        return Styles[0];
    }
    void SetStyle(UInt styleArg)
    {
        Styles[0] = styleArg;
        StyleCount = 1;
    }

    void OutputCachedData(GFile *out);
    void InputCachedData(GFile *in);

  private:
    UInt StyleCount;

#ifdef GFC_NO_FXPLAYER_EDGEAA
    UInt Styles[1];
#else
    UInt Styles[3];

    GRenderer::GouraudFillType FillType;
#endif

    GTL::garray<UInt16> TriangleIndices;
    GRenderer::CachedData TriangleIndicesCache;
};

class GFxCachedStroke : public GNewOverrideBase
{
  public:
    GFxCachedStroke();
    ~GFxCachedStroke();

    typedef GRenderer::Matrix Matrix;

    void AddShapePathVertices(const GCompoundShape &shape, UInt pathIndex, Float scaleMultiplier);

    UInt GetStyle() const
    {
        return Style;
    }
    void OutputCachedData(GFile *out);
    void InputCachedData(GFile *in);

#ifndef GFC_NO_FXPLAYER_STROKER
    void SetEdgeAADisabled(bool edgeAADisabledArg)
    {
        EdgeAADisabled = edgeAADisabledArg;
    }
#else
    void SetEdgeAADisabled(bool edgeAADisabled)
    {
        GUNUSED(edgeAADisabled);
    }
#endif

#if !defined(GFC_NO_FXPLAYER_EDGEAA) && !defined(GFC_NO_FXPLAYER_STROKER)
    bool IsUsingEdgeAA() const
    {
        return EdgeAA;
    }
#else
    bool IsUsingEdgeAA() const
    {
        return 0;
    }
#endif

    void Display(GFxDisplayContext &context, const GFxLineStyle &style, const Matrix &mat, Float scaleMultiplier,
                 Float errorTolerance, bool cxformAddAlpha, bool canBlend, bool scale9Grid);

  private:
    SInt Style;
    GTL::garray<SInt16> Coords;
    GRenderer::CachedData CoordsCache;
    GTL::garray<UInt> CoordCounts;

#ifndef GFC_NO_FXPLAYER_STROKER

    GFxMesh *pCachedMesh;
    Float CachedWidth;

    bool EdgeAADisabled;
#ifndef GFC_NO_FXPLAYER_EDGEAA

    bool EdgeAA;
    bool AllowCxformAddAlpha;
#endif
    bool UsedStrokerAA;

    bool CachedScaleFlag;
    Float CachedStrokeMatrixSx;
    Float CachedStrokeMatrixSy;

    GFxVertexArray Vertices;
    GRenderer::CachedData VerticesCache;

#ifdef GFC_BUILD_DEBUG
    bool RangeOverflowWarned;
#endif

    void BoundCheckPoint(GPointF *ppt, Float sx, Float sy);

#endif
};

class GFxMeshSet : public GNewOverrideBase
{
  public:
    GFxMeshSet(Float screenPixelSize = 20.0f, Float curveError = 20.0f * 0.75, bool edgeAADisabled = 0,
               bool optTriangles = true);
    virtual ~GFxMeshSet();

    Float GetCurveError() const
    {
        return PixelCurveError;
    }
    Float GetScreenPixelSize() const
    {
        return ScreenPixelSize;
    }

#ifndef GFC_NO_FXPLAYER_EDGEAA
    bool IsUsingEdgeAA() const
    {
        return EdgeAA;
    }
    void SetAllowCxformAddAlpha(bool allowArg)
    {
        AllowCxformAddAlpha = allowArg;
    }
    bool GetAllowCxformAddAlpha() const
    {
        return AllowCxformAddAlpha;
    }
    bool HasEdgeAAFailed() const
    {
        return EdgeAAFailed;
    }
#else
    bool IsUsingEdgeAA() const
    {
        return 0;
    }
    bool GetAllowCxformAddAlpha() const
    {
        return 1;
    }
    bool HasEdgeAAFailed() const
    {
        return 0;
    }
#endif
    bool IsOptimizingTriangles() const
    {
        return OptimizeTriangles;
    }

    void Display(GFxDisplayParams &params, bool scale9Grid);

    void AddTessellatedShape(const GCompoundShape &shape, const GFxFillStyle *pfills, UPInt fillsNum,
                             GFxDisplayContext *context, const GFxRenderConfig &rconfig);

    void AddTessellatedShape(const GCompoundShape &shapeArg, const GTL::garray<GFxFillStyle> &fillsArg,
                             GFxDisplayContext *contextArg, const GFxRenderConfig &rconfigArg)
    {
        UPInt szVar = fillsArg.size();
        AddTessellatedShape(shapeArg, (szVar > 0) ? &fillsArg[0] : NULL, szVar, contextArg, rconfigArg);
    }

    void AddTessellatedShape(const GCompoundShape &shapeArg, const GFxFillStyle *fillsArg, UPInt fillsNumArg,
                             GFxDisplayContext &contextArg)
    {
        AddTessellatedShape(shapeArg, fillsArg, fillsNumArg, &contextArg, *contextArg.GetRenderConfig());
    }

    void AddTessellatedShape(const GCompoundShape &shapeArg, const GTL::garray<GFxFillStyle> &fillsArg,
                             GFxDisplayContext &contextArg)
    {
        UPInt szVar = fillsArg.size();
        AddTessellatedShape(shapeArg, (szVar > 0) ? &fillsArg[0] : NULL, szVar, contextArg);
    }

    void SetShapeBounds(const GRectF &r, Float strokeExtent);

    void AddTexture9Grid(const GFxTexture9Grid &t9g);

    void SetImgAdjustMatrices(const GTL::garray<GFxScale9GridInfo::ImgAdjust> &adj);

    void OutputCachedData(GFile *out);
    void InputCachedData(GFile *in);

    void SetScale9GridKey(const Float *key, GFxCharacter *inst);
    bool Scale9GridFits(const Float *key) const;
    void SetCharacterInstance(GFxCharacter *instArg)
    {
        pInstance = instArg;
    }
    GFxCharacter *GetCharacterInstance() const
    {
        return pInstance;
    }

    Float GetScaleMultiplier() const
    {
        return ScaleMultiplier;
    }
    Float GetScaleMultiplierInv() const
    {
        return ScaleMultiplierInv;
    }

  private:
    Float ScreenPixelSize;
    Float PixelCurveError;

    Float ScaleMultiplier;
    Float ScaleMultiplierInv;

    bool EdgeAADisabled;

#ifndef GFC_NO_FXPLAYER_EDGEAA

    bool EdgeAA;
    bool EdgeAAFailed;

    bool AllowCxformAddAlpha;
#endif
    bool OptimizeTriangles;

    GTL::garray<GFxMesh> Meshes;
    GTL::garray<GFxCachedStroke> Strokes;

    typedef GRenderer::VertexXY16iCF32 VertexXY16iCF32;

    GFxVertexArray Vertices;
    GRenderer::CachedData VerticesCache;

    struct MeshSubShape
    {
        UInt MeshCount;
        UInt StrokeCount;
        UInt VertexStartIndex;
        UInt VertexCount;
        UInt Texture9GridIdx;

        MeshSubShape()
        {
            MeshCount = StrokeCount = VertexStartIndex = VertexCount = 0;
        }
    };

    GTL::garray<MeshSubShape> Shapes;

    Float *Scale9GridKey;
    GFxCharacter *pInstance;
    GTL::garray<GFxTexture9Grid> *pTexture9Grids;

    GTL::garray<GRenderer::Matrix> *pImgAdjustMatrices;
};

#ifndef GFC_NO_FXPLAYER_STROKER

static GINLINE GStroker::LineCapType GFx_SWFToFxStroke_LineCap(GFxLineStyle::LineStyle sArg)
{
    switch (sArg)
    {
    case GFxLineStyle::LineCap_None:
        return GStroker::ButtCap;
    case GFxLineStyle::LineCap_Square:
        return GStroker::SquareCap;
    case GFxLineStyle::LineCap_Round:
    default:
        break;
    }
    return GStroker::RoundCap;
}

static GINLINE GStroker::LineJoinType GFx_SWFToFxStroke_LineJoin(GFxLineStyle::LineStyle sArg)
{
    switch (sArg)
    {
    case GFxLineStyle::LineJoin_Bevel:
        return GStroker::BevelJoin;
    case GFxLineStyle::LineJoin_Miter:
        return GStroker::MiterJoin;
    case GFxLineStyle::LineJoin_Round:
    default:
        break;
    }
    return GStroker::RoundJoin;
}

#endif

#endif
