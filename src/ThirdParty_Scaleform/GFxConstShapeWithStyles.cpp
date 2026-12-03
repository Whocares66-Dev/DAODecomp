// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxConstShapeWithStyles.h"

void __cdecl FUN_0094D0E0(void *);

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
