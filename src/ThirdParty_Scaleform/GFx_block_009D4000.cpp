// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxFontCompactor.h"
#include "gfx/GFxScale9Grid.h"

extern const UByte g_gfxFontStyleMap[16];

static __forceinline void ApplyMatrix(const GMatrix2D *m, Float *x, Float *y)
{
    Float a = *x, b = *y;
    *x = b * m->M_[0][1] + a * m->M_[0][0] + m->M_[0][2];
    *y = b * m->M_[1][1] + m->M_[1][0] * a + m->M_[1][2];
}

// Transforms a point through three affine matrices, selecting the middle matrix by region.
// From src/ThirdParty_Scaleform/0x009D42A0_FUN_009D42A0.cpp
// FUNCTION: 0x009D42A0
void GFxScale9GridInfo::Transform(Float *x, Float *y) const
{
    ApplyMatrix(&ShapeMatrix, x, y);
    int c1 = *x > ResultingGrid.Right;
    int c2 = ResultingGrid.Bottom < *y;
    int c3 = *x < ResultingGrid.Left;
    int c4 = *y < ResultingGrid.Top;
    UInt i = (((c4 * 2 | c3) * 2 | c2) * 2 | c1);
    ApplyMatrix(&ResultingMatrices[g_gfxFontStyleMap[i]], x, y);
    ApplyMatrix(&InverseMatrix, x, y);
}

// From src/ThirdParty_Scaleform/0x009D7110_FUN_009D7110.cpp
// FUNCTION: 0x009D7110
bool GFxPairLess(const GFxFontCompactor::KerningPairType &a, const GFxFontCompactor::KerningPairType &b)
{
    return a.Char1 == b.Char1 ? a.Char2 < b.Char2 : a.Char1 < b.Char1;
}

// From src/ThirdParty_Scaleform/0x009D7590_FUN_009D7590.cpp
// FUNCTION: 0x009D7590
void GFxFontCompactor::StartGlyph()
{
    TmpVertices.removeAll();
    TmpContours.removeAll();
}
