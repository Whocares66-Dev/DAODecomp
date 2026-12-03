// The original translation unit of the object 0x00000000..0xFFFFFFFF (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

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
// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GArray.h"
#include "GFxResource.h"
#include "GRefCountBaseImpl.h"
#include <math.h>
#include <string.h>


class GFxResourceLib;

class Factory;

class SlotOwner
{
  public:
    void FUN_0090D660(GFxResource **, unsigned);
    GFxResource *FUN_00960910(int *);
};

class RefHolder
{
  public:
    int type;
    GFxResource *value;
    void *FUN_0095BAC0(GRefCountBaseImpl *);
};

GRefCountBaseImpl *__fastcall FUN_009D0190(void *, void *, GFxResourceLib *, int, Factory *, int, int, char);

class Image
{
  public:
    virtual void f0();
    virtual unsigned f1();
    virtual void f2();
    virtual void *f3(int);
};

struct Resource
{
    char pad[12];
    Image *image;
};

struct Context
{
    int *p0;
    int p4;
    int p8;
    Factory *factory;
    int p10;
    int p14;
    GFxResourceLib *lib;
    SlotOwner *owner;
};

struct Result
{
    void *image;
    GMatrix2D matrix;
    int x, y;
};

class FUN_009D0350_Class
{
  public:
    unsigned char type;
    char pad[3];
    void *source;
    RefHolder holder;
    GMatrix2D matrix;
    bool FUN_009D0350(Result *, Context *, float, GMatrix2D *);
};

__forceinline GFxResource *ResolveResource(RefHolder *h, SlotOwner *owner)
{
    if (!h->type)
        return h->value;
    GFxResource *local[2] = {0, 0};
    owner->FUN_0090D660(local, (unsigned)h->value);
    GFxResource *res = local[0];
    if (res)
        res->Release();
    return res;
}

// Resolves an image resource and computes its texture transform.

struct FUN_009D0730
{
    void Set(unsigned a, unsigned b, unsigned c, unsigned d);
};

// Copies four 32-bit values into the destination object.

extern const float DAT_00B55020;

struct ScaleformState
{
    char pad[12];
    volatile float scale;
    float inverse;
};

__forceinline float absval(float x)
{
    return x >= 0.0f ? x : -x;
}

__forceinline float maxval(float x, float y)
{
    return x < y ? y : x;
}

// Computes scale and inverse from four magnitudes and a margin.

struct Data009D1350
{
    float f0;
    float v0[8];
    int i0;
    float v1[8];
    int i1;
    float v2[8];
    int i2;
    float v3[8];
    int i3;
    float v4[8];
    int i4;
    float v5[8];
    int i5;
    float v6[8];
    int i6;
    float v7[8];
    int i7;
    float v8[8];
    int i8;
    int tail[2];
    Data009D1350 &FUN_009D1350(const Data009D1350 &);
};

// Copies the floating point groups and integer fields.

struct Data
{
    char pad[0x1b4];
    unsigned count;
    char pad2[8];
    int *pages;
};

struct Buffer
{
    unsigned short *data;
    void FUN_009D1820(int n);
};

struct Obj
{
    int state;
    int param;
    char pad[0x0c];
    Buffer buffer;
    int count;
    void FUN_009D1A40(int a, Data *data);
};

// Appends three 16-bit values from each paged record to the buffer.

struct GFxVertex
{
    float x, y;
};

struct GFxSource
{
    char pad0[0x14];
    GFxVertex **blocks;
};

struct GFxEntry
{
    GFxSource *source;
    unsigned count;
    unsigned start;
    char padC[8];
    int unk14;
};


struct GFxOutput
{
    int unk0;
    struct Buffer
    {
        short *data;
        unsigned size;
        void FUN_009D1820(unsigned);
    } buffer;
    char padC[0xc];
    GArrayDataBase<unsigned> indices;
    void FUN_009D1B50(GFxMesh *, unsigned, float);
};

// Appends scaled coordinate pairs and records their count.

struct FUN_009D1C40_Data
{
    volatile int unk00, unk04, unk08;
    int unk0C, unk10;
    volatile int unk14, unk18, unk1C, unk20, unk24;
};

// Initializes the object fields to zero and sentinel values.

// FUNCTION: 0x00946FD0 std::garray_base<GMatrix2D,std::garray<GMatrix2D> >::reserve
// FUNCTION: 0x009D0D60 std::garray_base<GFxCachedStroke,std::garray<GFxCachedStroke> >::reserve
// FUNCTION: 0x009D0E80 GStrokerAA::GStrokerAA
// FUNCTION: 0x009D0F00 GTessellator::GTessellator
// FUNCTION: 0x009D11F0 GTessellator::~GTessellator
// FUNCTION: 0x009D1820 std::garray<unsigned short>::resize_impl
// FUNCTION: 0x009D1890 std::garray<GFxMeshSet::MeshSubShape>::resize_impl
// FUNCTION: 0x009D38E0 std::garray<GFxMesh>::resize_impl

// FUNCTION: 0x009D0C90 GPodBVector<GTessellator::TriangleType,10>::~GPodBVector

// FUNCTION: 0x009D0DF0 std::garray_base<GFxTexture9Grid>::reserve
template void GTL::garray_base<GFxTexture9Grid, GTL::garray<GFxTexture9Grid> >::reserve(UPInt);

// From src/ThirdParty_Scaleform/0x009D1350_FUN_009D1350.cpp
// FUNCTION: 0x009D1350
Data009D1350 &Data009D1350::FUN_009D1350(const Data009D1350 &src)
{
    float x, y, z;
    f0 = src.f0;
    {
        x = src.v0[1];
        y = src.v0[2];
        z = src.v0[3];
        v0[0] = src.v0[0];
        v0[1] = x;
        v0[2] = y;
        v0[3] = z;
    }
    {
        float a = src.v0[5], b = src.v0[6], c = src.v0[7];
        v0[4] = src.v0[4];
        v0[5] = a;
        v0[6] = b;
        v0[7] = c;
    }
    i0 = src.i0;
    {
        x = src.v1[1];
        y = src.v1[2];
        z = src.v1[3];
        v1[0] = src.v1[0];
        v1[1] = x;
        v1[2] = y;
        v1[3] = z;
    }
    {
        float a = src.v1[5], b = src.v1[6], c = src.v1[7];
        v1[4] = src.v1[4];
        v1[5] = a;
        v1[6] = b;
        v1[7] = c;
    }
    i1 = src.i1;
    {
        x = src.v2[1];
        y = src.v2[2];
        z = src.v2[3];
        v2[0] = src.v2[0];
        v2[1] = x;
        v2[2] = y;
        v2[3] = z;
    }
    {
        float a = src.v2[5], b = src.v2[6], c = src.v2[7];
        v2[4] = src.v2[4];
        v2[5] = a;
        v2[6] = b;
        v2[7] = c;
    }
    i2 = src.i2;
    {
        x = src.v3[1];
        y = src.v3[2];
        z = src.v3[3];
        v3[0] = src.v3[0];
        v3[1] = x;
        v3[2] = y;
        v3[3] = z;
    }
    {
        float a = src.v3[5], b = src.v3[6], c = src.v3[7];
        v3[4] = src.v3[4];
        v3[5] = a;
        v3[6] = b;
        v3[7] = c;
    }
    i3 = src.i3;
    {
        x = src.v4[1];
        y = src.v4[2];
        z = src.v4[3];
        v4[0] = src.v4[0];
        v4[1] = x;
        v4[2] = y;
        v4[3] = z;
    }
    {
        float a = src.v4[5], b = src.v4[6], c = src.v4[7];
        v4[4] = src.v4[4];
        v4[5] = a;
        v4[6] = b;
        v4[7] = c;
    }
    i4 = src.i4;
    {
        x = src.v5[1];
        y = src.v5[2];
        z = src.v5[3];
        v5[0] = src.v5[0];
        v5[1] = x;
        v5[2] = y;
        v5[3] = z;
    }
    {
        float a = src.v5[5], b = src.v5[6], c = src.v5[7];
        v5[4] = src.v5[4];
        v5[5] = a;
        v5[6] = b;
        v5[7] = c;
    }
    i5 = src.i5;
    {
        x = src.v6[1];
        y = src.v6[2];
        z = src.v6[3];
        v6[0] = src.v6[0];
        v6[1] = x;
        v6[2] = y;
        v6[3] = z;
    }
    {
        float a = src.v6[5], b = src.v6[6], c = src.v6[7];
        v6[4] = src.v6[4];
        v6[5] = a;
        v6[6] = b;
        v6[7] = c;
    }
    i6 = src.i6;
    {
        x = src.v7[1];
        y = src.v7[2];
        z = src.v7[3];
        v7[0] = src.v7[0];
        v7[1] = x;
        v7[2] = y;
        v7[3] = z;
    }
    {
        float a = src.v7[5], b = src.v7[6], c = src.v7[7];
        v7[4] = src.v7[4];
        v7[5] = a;
        v7[6] = b;
        v7[7] = c;
    }
    i7 = src.i7;
    {
        x = src.v8[1];
        y = src.v8[2];
        z = src.v8[3];
        v8[0] = src.v8[0];
        v8[1] = x;
        v8[2] = y;
        v8[3] = z;
    }
    {
        float a = src.v8[5], b = src.v8[6], c = src.v8[7];
        v8[4] = src.v8[4];
        v8[5] = a;
        v8[6] = b;
        v8[7] = c;
    }
    i8 = src.i8;
    tail[0] = src.tail[0];
    tail[1] = src.tail[1];
    return *this;
}

// FUNCTION: 0x009D1930 std::garray::resize_impl
template void GTL::garray<GMatrix2D>::resize_impl(UPInt);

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
