// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxShapeWithStyles.h"
#include "dao_vc8_intrin.h"
#include "gfx/GFxRenderConfig.h"
#include "gfx/GFxMesh.h"
#include "gfx/GFxLoadProcess.h"
#include "gfx/GFxShapeCharacterDef.h"
#include "gfx/GFxConstShapeWithStyles.h"
#pragma intrinsic(_ReadWriteBarrier)

// FUNCTION: 0x0094A830
void GFxShapeWithStyles::PreTessellate(Float scale, const GFxRenderConfig &config, Float maxStroke)
{
    bool useEdgeAA;
    UInt key;
    struct
    {
        Float tolerance;
        UInt fillStylesNum;
        Float temp;
    } locals;
    if (config.IsUsingEdgeAA() && (config.IsEdgeAATextured() || !HasTexturedFill()))
    {
        useEdgeAA = true;
        locals.temp = (Float)(scale * 0.8410000205039978);
        locals.temp = locals.temp * locals.temp;
        key = (*(UInt *)&locals.temp >> 23) & 255;
    }
    else
    {
        useEdgeAA = false;
        locals.temp = scale;
        key = (*(UInt *)&locals.temp >> 24) & 127;
    }
    locals.temp = (Float)(20.0 / scale);
    PreTessellatedScaleKey = key;
    locals.tolerance = (Float)(locals.temp * 0.75 * config.GetMaxCurvePixelError());
    GFxMeshSet *mesh = new GFxMeshSet(locals.temp, locals.tolerance, !useEdgeAA, false);
    GCompoundShape cs;
    cs.SetCurveTolerance(locals.tolerance);
    cs.SetNonZeroFill((Flags2C & 8) != 0);
    if (Flags2C & Flags_ValidBounds)
        mesh->SetShapeBounds(Bound, maxStroke);

    GFxPathData::PathsIterator reader(this);

    locals.fillStylesNum = 0;
    const GFxFillStyle *pfillStyles = vf10_00944580(&locals.fillStylesNum);
    UInt end = reader.Count;
    while (reader.CurIndex < end)
    {
        if (reader.IsNewShape())
        {
            locals.temp = (Float)(locals.tolerance * 0.25);
            cs.RemoveShortSegments(locals.temp);
            mesh->AddTessellatedShape(cs, pfillStyles, locals.fillStylesNum, NULL, config);
            cs.RemoveAll();
            if (reader.CurIndex >= end)
                break;
            if (reader.IsNewShape())
                ++reader.CurPathsPtr;
            else
                reader.SkipComplex();
            ++reader.CurIndex;
            reader.CheckPage();
        }
        else
        {
            reader.AddForTessellation(&cs);
        }
        end = reader.Count;
    }
    locals.temp = (Float)(locals.tolerance * 0.25);
    cs.RemoveShortSegments(locals.temp);
    mesh->AddTessellatedShape(cs, pfillStyles, locals.fillStylesNum, NULL, config);
    CachedMeshes[PreTessellatedScaleKey] = mesh;
}

// FUNCTION: 0x0094C470
void GFxShapeWithStyles::vf04(GFxMeshSet *mesh, Float tolerance, GFxDisplayContext &ctx, GFxScale9GridInfo *s9g) const
{
    FUN_0094A640(mesh, tolerance, ctx, s9g, MaxStrokeExtent);
}

// FUNCTION: 0x0094CD30
GFxShapeWithStyles::GFxShapeWithStyles(UInt pageSize)
    : GFxShapeNoStyles(pageSize), StyleAllocator(0x1FE2), MaxStrokeExtent(100.0f)
{
    _ReadWriteBarrier();
    Flags2C |= 0xC0;
    pCachedMeshesS9g = 0;
    RectBound.SetRect(0, 0, 0, 0);
}

// FUNCTION: 0x0094CD90
void GFxShapeWithStyles::vf14_00455850(Float amount)
{
    MaxStrokeExtent = amount;
}

// FUNCTION: 0x0094CDA0
Float GFxShapeWithStyles::vf15_00948960() const
{
    return MaxStrokeExtent;
}

// FUNCTION: 0x0094CDB0
const GFxFillStyle *GFxShapeWithStyles::vf10_00944580(UInt *count) const
{
    *count = FillStyles.size();
    return FillStyles.size() > 0 ? &FillStyles[0] : 0;
}

// FUNCTION: 0x0094CDD0
const GFxLineStyle *GFxShapeWithStyles::vf11_00944580(UInt *count) const
{
    *count = LineStyles.size();
    return LineStyles.size() > 0 ? &LineStyles[0] : 0;
}

// FUNCTION: 0x0094CDF0
void GFxShapeWithStyles::vf13_00944590(const GFxFillStyle **fills, UInt *fillCount, const GFxLineStyle **lines,
                                       UInt *lineCount) const
{
    *fillCount = FillStyles.size();
    *lineCount = LineStyles.size();
    *fills = FillStyles.size() > 0 ? &FillStyles[0] : 0;
    *lines = LineStyles.size() > 0 ? &LineStyles[0] : 0;
}

// FUNCTION: 0x0094CE40
void GFxShapeWithStyles::vf12_009445C0(GFxDisplayParams *params) const
{
    params->FillStylesNum = (UInt)FillStyles.size();
    params->LineStylesNum = (UInt)LineStyles.size();
    params->pFillStyles = params->FillStylesNum > 0 ? &FillStyles[0] : NULL;
    params->pLineStyles = params->LineStylesNum > 0 ? &LineStyles[0] : NULL;
}

// FUNCTION: 0x0094CE80
void GFxShapeWithStyles::vf01_00948970(GRectF *__restrict out) const
{
    out->Left = RectBound.Left;
    out->Top = RectBound.Top;
    out->Right = RectBound.Right;
    out->Bottom = RectBound.Bottom;
}

// FUNCTION: 0x0094CEB0
void GFxShapeWithStyles::vf02_00455850(const GRectF *in)
{
    RectBound = *in;
}

// FUNCTION: 0x0094CEF0
void *GFxShapeWithStyles::vf09_004137B0()
{
    if (!pCachedMeshesS9g)
        pCachedMeshesS9g = new GTL::garray<GFxMeshSet *>;
    return pCachedMeshesS9g;
}

// Shared with every constant-zero virtual (0x004137B0).
UInt GFxShapeCharacterDef::GetVersion() const
{
    return 0;
}

// Destroys the entries and frees their array and its storage.
// FUNCTION: 0x0094D0E0
void FUN_0094D0E0(void *arrayArg)
{
    GTL::garray<void *> **array = static_cast<GTL::garray<void *> **>(arrayArg);
    if (*array)
    {
        unsigned count = (*array)->size();
        for (unsigned i = 0; i < count; ++i)
        {
            void *entry = (**array)[i];
            if (entry)
            {
                typedef void(__thiscall * Destroy)(void *, unsigned);
                (*(Destroy **)entry)[0](entry, 1);
            }
        }
        (*array)->clear();
        GTL::garray<void *> *p = *array;
        if (p)
        {
            p->~garray();
            GMemory::Free(p);
        }
        *array = 0;
    }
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

// FUNCTION: 0x0094D200
GFxShapeWithStyles::~GFxShapeWithStyles()
{
    FUN_0094D0E0(&pCachedMeshesS9g);
}

// FUNCTION: 0x0094D260 GFxConstShapeWithStyles::`scalar deleting destructor'

// FUNCTION: 0x0094D280 GFxShapeWithStyles::`scalar deleting destructor'
