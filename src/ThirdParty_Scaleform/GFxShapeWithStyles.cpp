// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxShapeWithStyles.h"
#include "dao_vc8_intrin.h"
#pragma intrinsic(_ReadWriteBarrier)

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

extern void __cdecl FUN_0094D0E0(void *);

// FUNCTION: 0x0094D200
GFxShapeWithStyles::~GFxShapeWithStyles()
{
    FUN_0094D0E0(&pCachedMeshesS9g);
}

// FUNCTION: 0x0094D280 GFxShapeWithStyles::`scalar deleting destructor'
