// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxConstShapeWithStyles.h"
#include "gfx/GCompoundShape.h"
#include "gfx/GFxMesh.h"
#include "gfx/GFxRenderConfig.h"

void __cdecl FUN_0094D0E0(void *);

// Builds and stores a pre-tessellated mesh set from a shape and render config.
// From src/ThirdParty_Scaleform/0x0094AA90_FUN_0094AA90.cpp
// FUNCTION: 0x0094AA90
void GFxConstShapeWithStyles::PreTessellate(Float scale, const GFxRenderConfig &config, Float maxStroke)
{
    bool edgeAA;
    UInt key;
    union {
        Float t;
        Float inv;
        volatile Float tolerance;
    } work;
    if (config.IsUsingEdgeAA() && (config.IsEdgeAATextured() || !HasTexturedFill()))
    {
        edgeAA = true;
        work.t = scale * 0.8410000205039978;
        work.t *= work.t;
        key = (*(UInt *)&work.t >> 23) & 255;
    }
    else
    {
        edgeAA = false;
        work.t = scale;
        key = (*(UInt *)&work.t >> 24) & 127;
    }
    work.inv = 20.0 / scale;
    PreTessellatedScaleKey = key;
    Float val = work.inv * 0.75 * config.GetMaxCurvePixelError();
    GFxMeshSet *mesh = new GFxMeshSet(work.inv, val, !edgeAA, false);
    GCompoundShape cs;
    cs.SetCurveTolerance(val);
    cs.SetNonZeroFill(((Flags2C >> 3) & 1) != 0);
    if (Flags2C & Flags_ValidBounds)
        mesh->SetShapeBounds(Bound, maxStroke);
    GFxSwfPathData::PathsIterator iter = GetNativePathsIterator();
    UInt n = 0;
    const GFxFillStyle *p = vf10_00944580(&n);
    while (!iter.IsFinished())
    {
        if (iter.IsNewShape())
        {
            work.tolerance = val * 0.25;
            cs.RemoveShortSegments(work.tolerance);
            mesh->AddTessellatedShape(cs, p, n, 0, config);
            cs.RemoveAll();
            iter.Skip();
        }
        else
            iter.AddForTessellation(&cs);
    }
    work.tolerance = val * 0.25;
    cs.RemoveShortSegments(work.tolerance);
    mesh->AddTessellatedShape(cs, p, n, 0, config);
    CachedMeshes[PreTessellatedScaleKey] = mesh;
}

// FUNCTION: 0x0094C440
void GFxConstShapeWithStyles::vf04(GFxMeshSet *mesh, Float tolerance, GFxDisplayContext &ctx,
                                   GFxScale9GridInfo *s9g) const
{
    FUN_0094A480(mesh, tolerance, ctx, s9g, MaxStrokeExtent);
}

// FUNCTION: 0x0094CAA0
GFxConstShapeWithStyles::GFxConstShapeWithStyles() throw()
{
    Flags2C |= Flags_StylesSupport | Flags_S9GSupport;
    MaxStrokeExtent = 100.0f;
    pPaths = 0;
    pCachedMeshesS9g = 0;
    pFillStyles = 0;
    pLineStyles = 0;
    LineStylesNum = 0;
    FillStylesNum = 0;
    RectBound.SetRect(0.0f, 0.0f, 0.0f, 0.0f);
}

// FUNCTION: 0x0094CAF0
const GFxFillStyle *GFxConstShapeWithStyles::vf10_00944580(UInt *count) const
{
    *count = FillStylesNum;
    return pFillStyles;
}

// FUNCTION: 0x0094CB00
const GFxLineStyle *GFxConstShapeWithStyles::vf11_00944580(UInt *count) const
{
    *count = LineStylesNum;
    return pLineStyles;
}

// FUNCTION: 0x0094CB10
void GFxConstShapeWithStyles::vf13_00944590(const GFxFillStyle **fills, UInt *fillCount, const GFxLineStyle **lines,
                                            UInt *lineCount) const
{
    *fills = pFillStyles;
    *fillCount = FillStylesNum;
    *lines = pLineStyles;
    *lineCount = LineStylesNum;
}

// FUNCTION: 0x0094CB40
void GFxConstShapeWithStyles::vf12_009445C0(GFxDisplayParams *params) const
{
    params->pFillStyles = pFillStyles;
    params->pLineStyles = pLineStyles;
    params->FillStylesNum = FillStylesNum;
    params->LineStylesNum = LineStylesNum;
}

// FUNCTION: 0x0094CB60
void GFxConstShapeWithStyles::vf14_00455850(Float value)
{
    MaxStrokeExtent = value;
}

// FUNCTION: 0x0094CB70
void GFxConstShapeWithStyles::vf01_00948970(GRectF *__restrict out) const
{
    out->Left = RectBound.Left;
    out->Top = RectBound.Top;
    out->Right = RectBound.Right;
    out->Bottom = RectBound.Bottom;
}

// FUNCTION: 0x0094CB90
void GFxConstShapeWithStyles::vf02_00455850(const GRectF *in)
{
    RectBound = *in;
}

// FUNCTION: 0x0094CBD0
void *GFxConstShapeWithStyles::vf09_004137B0()
{
    if (!pCachedMeshesS9g)
        pCachedMeshesS9g = new GTL::garray<GFxMeshSet *>;
    return pCachedMeshesS9g;
}

// FUNCTION: 0x0094D180
GFxConstShapeWithStyles::~GFxConstShapeWithStyles()
{
    FUN_0094D0E0(&pCachedMeshesS9g);
    for (UInt i = 0; i < FillStylesNum; ++i)
        pFillStyles[i].~GFxFillStyle();
    GMemory::Free(pFillStyles);
    for (UInt i = 0; i < LineStylesNum; ++i)
        pLineStyles[i].~GFxLineStyle();
    GMemory::Free(pLineStyles);
}

// FUNCTION: 0x0094D260 GFxConstShapeWithStyles::`scalar deleting destructor'

// FUNCTION: 0x00A55CB0
Float GFxConstShapeWithStyles::vf15_00948960() const
{
    return MaxStrokeExtent;
}
