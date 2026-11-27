// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxConstShapeWithStyles.h"

void __cdecl FUN_0094D0E0(void*);

// FUNCTION: 0x0094CB40
void GFxConstShapeWithStyles::vf12_009445C0(GFxDisplayParams* params) const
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

// FUNCTION: 0x0094CB90
void GFxConstShapeWithStyles::vf02_00455850(const GRectF* in)
{
    RectBound = *in;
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
