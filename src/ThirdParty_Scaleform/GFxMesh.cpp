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
#include "gfx/GFxEdgeAAGen.h"
#include "gfx/GCompoundShape.h"
#include "gfx/GFxRenderConfig.h"
#include <math.h>
#include <string.h>

// === FROM GFxMesh.cpp ===

// FUNCTION: 0x00946FD0 std::garray_base<GMatrix2D,std::garray<GMatrix2D> >::reserve

// From src/ThirdParty_Scaleform/0x009D0730_FUN_009D0730.cpp
// FUNCTION: 0x009D0730
void GFxMesh::SetEdgeAAStyles(UInt count, UInt style0, UInt style1, UInt style2)
{
    StyleCount = count;
    Styles[0] = style0;
    Styles[1] = style1;
    Styles[2] = style2;
}

// From src/ThirdParty_Scaleform/0x009D0750_FUN_009D0750.cpp
// FUNCTION: 0x009D0750
void GFxCachedStroke::BoundCheckPoint(GPointF *ppt, Float sx, Float sy)
{
    GUNUSED2(sx, sy);
    if (fabs(ppt->x) > 32767.0)
        ppt->x = ppt->x > 32767.0f ? 32767.0f : -32768.0f;
    if (fabs(ppt->y) > 32767.0)
        ppt->y = ppt->y > 32767.0f ? 32767.0f : -32768.0f;
}

// Shared ICF stub (0x00423EE0).
void GFxMesh::SetGouraudFillType(GRenderer::GouraudFillType gft)
{
    FillType = gft;
}

// From src/ThirdParty_Scaleform/0x009D07F0_FUN_009D07F0.cpp
// FUNCTION: 0x009D07F0
void GFxMeshSet::SetScale9GridKey(const Float *key, GFxCharacter *inst)
{
    if (Scale9GridKey == 0)
        Scale9GridKey = (Float *)GALLOC(sizeof(Float) * GFxScale9GridInfo::KeySize);
    for (UInt i = 0; i < GFxScale9GridInfo::KeySize; ++i)
        Scale9GridKey[i] = key[i];
    pInstance = inst;
}

// From src/ThirdParty_Scaleform/0x009D0900_FUN_009D0900.cpp
// FUNCTION: 0x009D0900
bool GFxMeshSet::Scale9GridFits(const Float *key) const
{
    if (!Scale9GridKey)
        return false;
    return memcmp(Scale9GridKey, key, GFxScale9GridInfo::KeySize * sizeof(Float)) == 0;
}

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

// === FROM GFxMeshSet.cpp ===

extern const float DAT_00B55020;

static __forceinline Float absval(Float x)
{
    return x >= 0.0f ? x : -x;
}

static __forceinline Float maxval(Float x, Float y)
{
    return x < y ? y : x;
}

// From src/ThirdParty_Scaleform/0x009D0B40_FUN_009D0B40.cpp
// FUNCTION: 0x009D0B40
void GFxMeshSet::SetShapeBounds(const GRectF &r, Float strokeExtent)
{
    Float a = absval(r.Bottom);
    Float b = absval(r.Top);
    Float c = maxval(a, b);
    Float d = absval(r.Right);
    Float e = absval(r.Left);
    Float f = maxval(d, e);
    Float z = maxval(c, f);
    if (z < 0.01f)
    {
        (volatile Float &)ScaleMultiplier = 1.0f;
        ScaleMultiplierInv = 1.0f / (volatile Float &)ScaleMultiplier;
        return;
    }
    Float m = (Float)(strokeExtent + strokeExtent + 50.0 + 20.0);
    m = (Float)(m < 2000.0 ? (double)DAT_00B55020 : (double)m);
    z += m;
    (volatile Float &)ScaleMultiplier = (Float)(32766.0 / z);
    ScaleMultiplierInv = 1.0f / (volatile Float &)ScaleMultiplier;
}

// FUNCTION: 0x009D0C90 GPodBVector<GTessellator::TriangleType,10>::~GPodBVector

// FUNCTION: 0x009D0CD0 std::garray_base::reserve
template void GTL::garray_base<UInt16, GTL::garray<UInt16> >::reserve(UPInt);

// FUNCTION: 0x009D0D60 std::garray_base<GFxCachedStroke,std::garray<GFxCachedStroke> >::reserve

// FUNCTION: 0x009D0DF0 std::garray_base<GFxTexture9Grid>::reserve
template void GTL::garray_base<GFxTexture9Grid, GTL::garray<GFxTexture9Grid> >::reserve(UPInt);

// FUNCTION: 0x009D0E80 GStrokerAA::GStrokerAA

// FUNCTION: 0x009D0F00 GTessellator::GTessellator

// FUNCTION: 0x009D11F0 GTessellator::~GTessellator

// FUNCTION: 0x009D1350 GFxTexture9Grid::operator=
GFxTexture9Grid &(GFxTexture9Grid::*EmitTexture9GridAssign())(const GFxTexture9Grid &)
{
    return &GFxTexture9Grid::operator=;
}

// FUNCTION: 0x009D1820 std::garray<unsigned short>::resize_impl

// FUNCTION: 0x009D1890 std::garray<GFxMeshSet::MeshSubShape>::resize_impl

// FUNCTION: 0x009D1930 std::garray::resize_impl
template void GTL::garray<GMatrix2D>::resize_impl(UPInt);

// From src/ThirdParty_Scaleform/0x009D19D0_FUN_009D19D0.cpp
// FUNCTION: 0x009D19D0 std::garray<GFxTexture9Grid>::resize_impl
template void GTL::garray<GFxTexture9Grid>::resize_impl(size_t newSize);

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

// From src/ThirdParty_Scaleform/0x009D1B50_FUN_009D1B50.cpp
// FUNCTION: 0x009D1B50
void GFxCachedStroke::AddShapePathVertices(const GCompoundShape &shape, UInt pathIndex, Float scaleMultiplier)
{
    const GCompoundShape::SPath &path = shape.GetPath(pathIndex);
    UPInt baseIdx = Coords.size();
    if (baseIdx == 0)
        Style = path.GetLineStyle();
    UInt numVerts = path.GetNumVertices();
    UInt n = numVerts * 2;
    Coords.resize(baseIdx + n);
    for (UInt i = 0; i < numVerts; ++i)
    {
        Coords[baseIdx + i * 2] = (SInt16)(path.GetVertex(i).x * scaleMultiplier);
        Coords[baseIdx + i * 2 + 1] = (SInt16)(path.GetVertex(i).y * scaleMultiplier);
    }
    CoordCounts.push_back(n);
}

// FUNCTION: 0x009D1C40
GFxMesh::GFxMesh()
{
    StyleCount = 0;
    Styles[0] = (UInt)GFxPathConsts::Style_None;
    Styles[1] = (UInt)GFxPathConsts::Style_None;
    Styles[2] = (UInt)GFxPathConsts::Style_None;
    FillType = GRenderer::GFill_Color;
}

// From src/ThirdParty_Scaleform/0x009D1C70_FUN_009D1C70.cpp
// FUNCTION: 0x009D1C70
GFxCachedStroke::GFxCachedStroke() : Vertices(GRenderer::Vertex_None, 0)
{
    CachedWidth = -4.0f;
    pCachedMesh = 0;
    CachedStrokeMatrixSx = 0.0f;
    CachedScaleFlag = false;
    EdgeAADisabled = false;
    CachedStrokeMatrixSy = 0.0f;
    UsedStrokerAA = false;
    EdgeAA = false;
    AllowCxformAddAlpha = false;
    Style = -1;
}

// Builds or reuses the line mesh and draws it with the active stroke style.
// FUNCTION: 0x009D1CD0
void GFxCachedStroke::Display(GFxDisplayContext &context, const GFxLineStyle &style, const Matrix &mat,
                              Float multiplier, Float error, bool addAlpha, bool canBlend, bool scale9)
{
    const GFxRenderConfig &config = *context.GetRenderConfig();
    float widthScale = 1.0f;
    float scale = 1.0f;
    float width = float(style.GetWidth());
    bool transform = true;
    bool reuse = false;
    float sx, sy;
    float pixels;
    float angle, weight;
    bool useAAStroker = !canBlend;
    if (style.CanBlend())
        useAAStroker = false;
    bool edge = config.IsUsingEdgeAA();
    if (style.HasComplexFill() && !config.IsEdgeAATextured())
        edge = false;

    if (config.GetStrokeRenderFlags() == GFxRenderConfig::RF_StrokeHairline || !style.GetWidth())
        goto hairline;
    sx = scale9 ? 1.0f : float(mat.GetXScale());
    sy = scale9 ? 1.0f : float(mat.GetYScale());
    switch (style.GetScaling())
    {
    case GFxLineStyle::LineScaling_None:
        widthScale = 1.0f;
        scale = float(sqrtf(sx * sx + sy * sy) * 0.7071067690849304);
        break;
    case GFxLineStyle::LineScaling_Normal:
        scale = float(sqrtf(sx * sx + sy * sy) * 0.7071067690849304);
        if (config.GetStrokeRenderFlags() != GFxRenderConfig::RF_StrokeNormal && !scale9)
        {
            transform = false;
            widthScale = 1.0f;
        }
        else
            widthScale = scale;
        break;
    case GFxLineStyle::LineScaling_Vertical: {
        angle = float(mat.GetRotation());
        float projected = cosf(float(angle - 0.7853981852531433));
        weight = float(GTL::gmax<Float>(projected, 0) * 1.4142135381698608);
        float x = sx * sinf(angle);
        float y = sy * cosf(angle);
        widthScale = weight * sqrtf(x * x + y * y);
        scale = widthScale;
        break;
    }
    case GFxLineStyle::LineScaling_Horizontal: {
        angle = float(mat.GetRotation());
        float projected = cosf(float(angle + 0.7853981852531433));
        weight = float(GTL::gmax<Float>(projected, 0) * 1.4142135381698608);
        float x = sx * cosf(angle);
        float y = sy * sinf(angle);
        widthScale = weight * sqrtf(x * x + y * y);
        scale = widthScale;
        break;
    }
    }
    pixels = width * scale * context.GetPixelScale();
    if (pixels <= config.GetStrokerAAWidth() * 20.0)
        useAAStroker = true;
    if (!transform && pixels < 20.0)
        width = float(20.0 / (context.GetPixelScale() * scale));
    width *= widthScale;

    if (pCachedMesh)
    {
        if (transform == CachedScaleFlag && (!UsedStrokerAA || useAAStroker == UsedStrokerAA) && edge == EdgeAA &&
            (!addAlpha || AllowCxformAddAlpha) && width > CachedWidth - 4.0 && width < CachedWidth + 4.0)
        {
            if (!transform)
                reuse = true;
            else
            {
                // GetXScale can change sign when the transform is reflected.
                float epsilon = float(multiplier * 7.812500371073838e-06);
                if (sy >= CachedStrokeMatrixSy - epsilon && sy <= CachedStrokeMatrixSy + epsilon &&
                    ((sx >= CachedStrokeMatrixSx - epsilon && sx <= CachedStrokeMatrixSx + epsilon) ||
                     (sx >= -CachedStrokeMatrixSx - epsilon && sx <= -CachedStrokeMatrixSx + epsilon)))
                    reuse = true;
            }
        }
        if (!reuse)
        {
            VerticesCache.ReleaseData(GRenderer::Cached_Vertex);
            pCachedMesh->Clear();
            Vertices.Clear();
        }
    }
    else if (!(pCachedMesh = new GFxMesh))
        return;

    if (!reuse)
    {
        Matrix forward, inverse;
        bool buildEdgeAA = config.IsUsingEdgeAA() && !EdgeAADisabled;
        if (style.HasComplexFill() && !config.IsEdgeAATextured())
            buildEdgeAA = false;
        if (addAlpha && !config.HasVertexFormat(GRenderer::Vertex_XY16iCF32))
        {
            if (config.HasCxformAddAlpha())
                buildEdgeAA = false;
            else
                addAlpha = false;
        }
        if (transform)
        {
            forward.M_[0][0] = mat.M_[0][0];
            forward.M_[1][0] = mat.M_[1][0];
            forward.M_[0][1] = mat.M_[0][1];
            forward.M_[1][1] = mat.M_[1][1];
            inverse.SetInverse(forward);
        }
        GCompoundShape path;
        UInt pathCoord, i, count, coordIndex;
        GPointF point;
        for (i = 0, coordIndex = 0; i < CoordCounts.size(); ++i)
        {
            count = CoordCounts[i];
            path.BeginPath(-1, -1, Style);
            if (transform)
            {
                for (pathCoord = 0; pathCoord < count; pathCoord += 2, coordIndex += 2)
                {
                    forward.Transform(&point, GPointF(float(Coords[coordIndex]), float(Coords[coordIndex + 1])));
                    path.AddVertex(point.x, point.y);
                }
            }
            else
            {
                for (pathCoord = 0; pathCoord < count; pathCoord += 2, coordIndex += 2)
                    path.AddVertex(float(Coords[coordIndex]), float(Coords[coordIndex + 1]));
            }
        }

        if (useAAStroker)
        {
            GStrokerAA stroker;
            stroker.SetStartLineCap(GFx_SWFToFxStroke_LineCap(style.GetStartCap()));
            stroker.SetEndLineCap(GFx_SWFToFxStroke_LineCap(style.GetEndCap()));
            stroker.SetLineJoin(GFx_SWFToFxStroke_LineJoin(style.GetJoin()));
            if (style.GetJoin() == GFxLineStyle::LineJoin_Miter)
                stroker.SetMiterLimit(style.GetMiterSize());
            stroker.SetCurveTolerance(multiplier * error);
            if (buildEdgeAA)
            {
                float fringe = float(multiplier * 20.0 / context.GetPixelScale());
                if (!transform)
                    fringe /= scale;
                stroker.SetAntiAliasWidth(fringe);
                stroker.SetSolidWidth(GTL::gmax(0.0f, width * multiplier - fringe));
            }
            else
            {
                stroker.SetAntiAliasWidth(0.0f);
                stroker.SetSolidWidth(width * multiplier);
            }
            stroker.Tessellate(path, Style);
            if (buildEdgeAA)
            {
                AllowCxformAddAlpha = addAlpha;
                UInt32 fillColor, outsideColor;
                UInt32 insideFactor = 0, outsideFactor = 0;
                {
                    GColor color = style.GetColor();
                    GColor swapped = color;
                    swapped.SetBlue(color.GetRed());
                    swapped.SetRed(color.GetBlue());
                    fillColor = swapped.Raw;
                }
                if (addAlpha || style.HasComplexFill())
                {
                    Vertices.SetFormat(GRenderer::Vertex_XY16iCF32);
                    if (style.HasComplexFill())
                    {
                        insideFactor = 0xffffffffu;
                        outsideFactor = 0x00ffffffu;
                    }
                    else
                    {
                        insideFactor = 0xff000000u;
                        outsideFactor = 0;
                    }
                    outsideColor = fillColor;
                }
                else
                {
                    Vertices.SetFormat(GRenderer::Vertex_XY16iC32);
                    outsideColor = fillColor & 0x00ffffff;
                }
                pCachedMesh->SetEdgeAAStyles(1, 0, ~0u, ~0u);
                pCachedMesh->SetGouraudFillType(style.HasComplexFill() ? GRenderer::GFill_1Texture
                                                                       : GRenderer::GFill_Color);
                if (stroker.GetNumVertices() <= 0xfffe)
                {
                    Vertices.Resize(stroker.GetNumVertices());
                    if (transform)
                    {
                        for (i = 0; i < stroker.GetNumVertices(); ++i)
                        {
                            const GStrokerAA::VertexType &vertex = stroker.GetVertex(i);
                            inverse.Transform(&point, GPointF(vertex.x, vertex.y));
                            BoundCheckPoint(&point, sx, sy);
                            GFxVertexRef out = Vertices.GetVertexRef(i);
                            UInt32 color = vertex.id == -1 ? outsideColor : fillColor;
                            UInt32 factor = vertex.id == -1 ? outsideFactor : insideFactor;
                            out.InitVertex(point.x, point.y, color);
                            out.SetFactor(factor);
                        }
                    }
                    else
                    {
                        for (i = 0; i < stroker.GetNumVertices(); ++i)
                        {
                            const GStrokerAA::VertexType &vertex = stroker.GetVertex(i);
                            GFxVertexRef out = Vertices.GetVertexRef(i);
                            UInt32 color = vertex.id == -1 ? outsideColor : fillColor;
                            UInt32 factor = vertex.id == -1 ? outsideFactor : insideFactor;
                            out.InitVertex(vertex.x, vertex.y, color);
                            out.SetFactor(factor);
                        }
                    }
                    EdgeAA = true;
                }
            }
            else
            {
                Vertices.SetFormat(GRenderer::Vertex_XY16i);
                Vertices.Resize(stroker.GetNumVertices());
                pCachedMesh->SetStyle(0);
                if (transform)
                {
                    for (i = 0; i < stroker.GetNumVertices(); ++i)
                    {
                        const GStrokerAA::VertexType &vertex = stroker.GetVertex(i);
                        inverse.Transform(&point, GPointF(vertex.x, vertex.y));
                        BoundCheckPoint(&point, sx, sy);
                        Vertices.GetVertexRef(i).InitVertex(point.x, point.y);
                    }
                }
                else
                {
                    for (i = 0; i < stroker.GetNumVertices(); ++i)
                    {
                        const GStrokerAA::VertexType &vertex = stroker.GetVertex(i);
                        Vertices.GetVertexRef(i).InitVertex(vertex.x, vertex.y);
                    }
                }
            }
            if (Vertices.GetSize())
            {
                for (i = 0; i < stroker.GetNumTriangles(); ++i)
                {
                    const GStrokerAA::TriangleType &tri = stroker.GetTriangle(i);
                    pCachedMesh->AddTriangle(UInt16(tri.v1), UInt16(tri.v2), UInt16(tri.v3));
                }
            }
            context.AddTessTriangles(pCachedMesh->GetTriangleCount());
        }
        else
        {
            GTessellator tess;
            GStroker stroker;
            GCompoundShape outline;
            float fringe = float(-10.0 * multiplier / context.GetPixelScale());
            if (!transform)
                fringe /= scale;
            float thickness = width * multiplier;
            if (buildEdgeAA)
            {
                thickness += fringe + fringe;
                if (thickness < 1.0f)
                    thickness = 1.0f;
            }
            stroker.SetLineJoin(GFx_SWFToFxStroke_LineJoin(style.GetJoin()));
            stroker.SetStartLineCap(GFx_SWFToFxStroke_LineCap(style.GetStartCap()));
            stroker.SetEndLineCap(GFx_SWFToFxStroke_LineCap(style.GetEndCap()));
            stroker.SetWidth(thickness);
            if (style.GetJoin() == GFxLineStyle::LineJoin_Miter)
                stroker.SetMiterLimit(style.GetMiterSize());
            outline.SetCurveTolerance(multiplier * error);
            outline.RemoveAll();
            stroker.GenerateStroke(path, Style, outline);
            tess.SetFillRule(GTessellator::FillNonZero);
            const bool optimize = config.IsOptimizingTriangles();
            tess.SetDirOptimization(true);
            tess.SetCoherenceOptimization(optimize);
            tess.SetMonotoneOptimization(optimize);
            tess.SetPilotTriangulation(optimize);
            tess.Monotonize(outline, 1);
            if (tess.GetNumVertices())
            {
                VerticesCache.ReleaseData(GRenderer::Cached_Vertex);
                EdgeAA = false;
                if (buildEdgeAA)
                {
                    GTL::garray<GFxFillStyle> fills;
                    if (style.HasComplexFill())
                        fills.push_back(*style.GetComplexFill());
                    else
                    {
                        GFxFillStyle solid;
                        solid.SetColor(style.GetColor());
                        fills.push_back(solid);
                    }
                    GFxEdgeAAGenerator aa(tess, &fills[0], fills.size());
                    if (style.HasComplexFill())
                        aa.SetDefaultFactorRGB(0x00ffffff);
                    aa.ProcessAndSortEdges(fringe, GEdgeAA::AA_OuterEdges);
                    if (aa.GetVertexCount() <= 0xfffe)
                    {
                        AllowCxformAddAlpha = addAlpha;
                        if (addAlpha || style.HasComplexFill())
                            Vertices.SetFormat(GRenderer::Vertex_XY16iCF32);
                        else
                            Vertices.SetFormat(GRenderer::Vertex_XY16iC32);
                        bool generated = transform ? aa.GenerateSolidMesh(&Vertices, pCachedMesh, inverse)
                                                   : aa.GenerateSolidMesh(&Vertices, pCachedMesh, 1.0f);
                        context.AddTessTriangles(pCachedMesh->GetTriangleCount());
                        if (generated)
                            EdgeAA = true;
                        if (generated && style.HasComplexFill())
                        {
                            pCachedMesh->SetEdgeAAStyles(1, 0, ~0u, ~0u);
                            pCachedMesh->SetGouraudFillType(GRenderer::GFill_1Texture);
                        }
                    }
                }
                if (!EdgeAA)
                {
                    Vertices.SetFormat(GRenderer::Vertex_XY16i);
                    Vertices.Resize(tess.GetNumVertices());
                    if (transform)
                    {
                        for (i = 0; i < tess.GetNumVertices(); ++i)
                        {
                            const GPointType &vertex = tess.GetVertex(i);
                            inverse.Transform(&point, GPointF(vertex.x, vertex.y));
                            BoundCheckPoint(&point, sx, sy);
                            Vertices.GetVertexRef(i).InitVertex(point.x, point.y);
                        }
                    }
                    else
                    {
                        for (i = 0; i < tess.GetNumVertices(); ++i)
                        {
                            const GPointType &vertex = tess.GetVertex(i);
                            Vertices.GetVertexRef(i).InitVertex(vertex.x, vertex.y);
                        }
                    }
                    for (i = 0; i < tess.GetNumMonotones(); ++i)
                    {
                        tess.TriangulateMonotone(i);
                        pCachedMesh->AddTriangles(0, tess);
                    }
                    context.AddTessTriangles(pCachedMesh->GetTriangleCount());
                }
            }
        }

        UsedStrokerAA = useAAStroker;
        CachedWidth = width;
        CachedScaleFlag = transform;
        CachedStrokeMatrixSx = sx;
        CachedStrokeMatrixSy = sy;
        AllowCxformAddAlpha = addAlpha;
    }
    if (Vertices.GetSize())
    {
        GRenderer::CacheProvider cache(&VerticesCache);
        Vertices.ApplyToRenderer(config.GetRenderer(), &cache);
        GFxFillStyle solid;
        Float factor = 1.0f;
        const GFxFillStyle *fill = 0;
        UInt fillCount = 0;
        if (style.HasComplexFill())
        {
            fill = style.GetComplexFill();
            fillCount = 1;
            factor = 1.0f / multiplier;
        }
        else if (!EdgeAA)
        {
            fill = &solid;
            fillCount = 1;
            solid.SetColor(style.GetColor());
        }
        pCachedMesh->Display(context, fill, fillCount, 0, Vertices.GetSize(), factor, 0, EdgeAA);
    }
    return;
hairline:
    style.Apply(config.GetRenderer());
    GRenderer::CacheProvider vertices(&CoordsCache);
    config.GetRenderer()->SetVertexData(&Coords[0], Coords.size() >> 1, GRenderer::Vertex_XY16i, &vertices);
    unsigned offset = 0;
    for (unsigned i = 0; i < CoordCounts.size(); ++i)
    {
        config.GetRenderer()->DrawLineStrip(offset >> 1, (CoordCounts[i] >> 1) - 1);
        offset += CoordCounts[i];
    }
}

// FUNCTION: 0x009D33E0 GFxMeshSet::Display
void GFxMeshSet::Display(GFxDisplayParams &params, bool scale9Grid)
{
    GRenderer *prenderer = params.Context.GetRenderer();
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
            GFxTexture9Grid &t9g = (*pTexture9Grids)[Shapes[i].Texture9GridIdx];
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
            const GRenderer::Matrix *imgAdjust = 0;
            if (pImgAdjustMatrices)
                imgAdjust = &(*pImgAdjustMatrices)[0];
            for (j = 0; j < Shapes[i].MeshCount && meshIndex < Meshes.size(); ++j, ++meshIndex)
                Meshes[meshIndex].Display(params.Context, params.FillStylesNum ? params.pFillStyles : 0,
                                          params.FillStylesNum, Shapes[i].VertexStartIndex, Shapes[i].VertexCount,
                                          ScaleMultiplierInv, imgAdjust, EdgeAA);
            if (Shapes[i].StrokeCount)
            {
                GRenderer::Matrix strokeMat(mat);
                strokeMat.M_[0][2] += offset;
                strokeMat.M_[1][2] += offset;
                prenderer->SetMatrix(strokeMat);
                const bool cxformAddAlpha = AllowCxformAddAlpha || params.Cx.M_[3][1] > 0.0f;
                for (j = 0; j < Shapes[i].StrokeCount && strokeIndex < Strokes.size(); ++j, ++strokeIndex)
                    Strokes[strokeIndex].Display(params.Context, params.pLineStyles[Strokes[strokeIndex].GetStyle()],
                                                 params.Mat, ScaleMultiplier, PixelCurveError, cxformAddAlpha, canBlend,
                                                 scale9Grid);
                dirty = true;
            }
        }
    }
    prenderer->SetVertexData(0, 0, GRenderer::Vertex_None);
    prenderer->SetIndexData(0, 0, GRenderer::Index_None);
}

// FUNCTION: 0x009D3710
void GFxMeshSet::SetImgAdjustMatrices(const GTL::garray<GFxScale9GridInfo::ImgAdjust> &adjustments)
{
    if (!pImgAdjustMatrices)
        pImgAdjustMatrices = new GTL::garray<GRenderer::Matrix>;
    pImgAdjustMatrices->resize(adjustments.size());
    for (UPInt i = 0; i < adjustments.size(); ++i)
        (*pImgAdjustMatrices)[i] = adjustments[i].Matrix;
}

// A 9-grid texture gets a sub-shape of its own that refers only to the texture.
// FUNCTION: 0x009D37A0
GFxCachedStroke::~GFxCachedStroke()
{
    VerticesCache.ReleaseData(GRenderer::Cached_Vertex);
    CoordsCache.ReleaseData(GRenderer::Cached_Vertex);
    if (pCachedMesh)
        delete pCachedMesh;
}

// FUNCTION: 0x009D3840
void GFxMeshSet::AddTexture9Grid(const GFxTexture9Grid &t9g)
{
    if (!pTexture9Grids)
        pTexture9Grids = new GTL::garray<GFxTexture9Grid>;
    MeshSubShape shape;
    shape.MeshCount = 0;
    shape.StrokeCount = 0;
    shape.VertexStartIndex = 0;
    shape.VertexCount = 0;
    shape.Texture9GridIdx = (UInt)pTexture9Grids->size();
    pTexture9Grids->push_back(t9g);
    Shapes.push_back(shape);
    EdgeAA = !EdgeAADisabled;
}

// FUNCTION: 0x009D38E0 std::garray<GFxMesh>::resize_impl

// FUNCTION: 0x009D3A40 std::garray<GFxCachedStroke>::resize_impl

// FUNCTION: 0x009D3B10
void GFxMeshSet::AddTessellatedShape(const GCompoundShape &shape, const GFxFillStyle *pfills, UPInt fillsNum,
                                     GFxDisplayContext *context, const GFxRenderConfig &rconfig)
{
    UInt i, j;
    GTessellator tess;
    MeshSubShape subShape;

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
        GFxVertexArray newVertices;
        UInt meshCount = 0;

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
                subShape.VertexStartIndex = Vertices.GetSize();
                subShape.VertexCount = newVertices.GetSize();
                subShape.MeshCount = meshCount;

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
        subShape.VertexStartIndex = Vertices.GetSize();
        subShape.VertexCount = tess.GetNumVertices();

        if (Vertices.GetFormat() == GRenderer::Vertex_None)
            Vertices.SetFormat(GRenderer::Vertex_XY16i);

        Vertices.Resize(subShape.VertexStartIndex + subShape.VertexCount);

        if (Vertices.GetSize() == subShape.VertexStartIndex + subShape.VertexCount)
        {
            for (i = 0, j = subShape.VertexStartIndex; i < subShape.VertexCount; i++, j++)
            {
                const GPointType &pt = tess.GetVertex(i);
                Vertices.GetVertexRef(j).InitVertex(pt.x * ScaleMultiplier, pt.y * ScaleMultiplier);
            }
        }
        else
        {
            return;
        }

        for (i = 0; i < tess.GetNumMonotones(); i++)
        {
            const GTessellator::MonotoneType &m = tess.GetMonotone(i);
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
        const GCompoundShape::SPath &p = shape.GetPath(i);

        if (p.GetLineStyle() >= 0 && p.GetNumVertices() > 1)
        {
            Strokes.resize(Strokes.size() + 1);
            subShape.StrokeCount++;
            Strokes.back().SetEdgeAADisabled(EdgeAADisabled);
            Strokes.back().AddShapePathVertices(shape, i, ScaleMultiplier);

            for (j = i + 1; j < shape.GetNumPaths(); j++)
            {
                const GCompoundShape::SPath &p2 = shape.GetPath(j);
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
