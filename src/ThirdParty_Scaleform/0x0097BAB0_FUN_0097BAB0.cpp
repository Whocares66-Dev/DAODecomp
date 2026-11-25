// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxCharacter.h"

// Fills geomData with the character's position, scale, rotation and matrix, or copies the stored geometry.
// FUNCTION: 0x0097BAB0
GFxASCharacter::GeomDataType& GFxASCharacter::GetGeomData(GeomDataType& geomData) const
{
    if (!pGeomData)
    {
        const Matrix& m = GetMatrix();
        geomData.X = int(m.GetX());
        geomData.Y = int(m.GetY());
        geomData.XScale = m.GetXScale()*(Double)100.;
        geomData.YScale = m.GetYScale()*(Double)100.;
        geomData.Rotation = (m.GetRotation()*(Double)180.)/GFC_MATH_PI;
        geomData.OrigMatrix = Matrix_1;
    }
    else
    {
        geomData = *pGeomData;
    }
    return geomData;
}
