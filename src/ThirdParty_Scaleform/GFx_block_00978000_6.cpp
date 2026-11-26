// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxFontGlyphPacker.h"
#include "gfx/GFxCharacter.h"

// From src/ThirdParty_Scaleform/0x00979F50_FUN_00979F50.cpp
// FUNCTION: 0x00979F50 std::ghash_set::add
void GFxFontGlyphPacker::generateGlyphInfo(GTL::garray<GlyphInfo>* glyphs, GFxFontResource* f)
{
    GlyphGeometryKey k;
    GlyphGeometryHash.set(k, 0);
}

// From src/ThirdParty_Scaleform/0x0097B090_FUN_0097B090.cpp
// FUNCTION: 0x0097B090
void GFxCharacter::GetLevelMatrix(Matrix *pm) const
{
    GASSERT(pm);
    if (pParent)
    {
        pParent->GetLevelMatrix(pm);
        pm->Prepend(GetMatrix());
    }
    else
    {
        *pm = Matrix();
    }
}

// From src/ThirdParty_Scaleform/0x0097B140_FUN_0097B140.cpp
// FUNCTION: 0x0097B140
GRenderer::BlendType GFxCharacter::GetActiveBlendMode() const
{
    GRenderer::BlendType blend = GRenderer::Blend_None;
    const GFxCharacter* pchar = this;
    while (pchar)
    {
        blend = pchar->GetBlendMode();
        if (blend > GRenderer::Blend_Layer)
            return blend;
        pchar = pchar->GetParent();
    }
    return blend;
}

// From src/ThirdParty_Scaleform/0x0097BAB0_FUN_0097BAB0.cpp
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

// From src/ThirdParty_Scaleform/0x0097BE70_FUN_0097BE70.cpp
// FUNCTION: 0x0097BE70
GFxGenericCharacter::GFxGenericCharacter(GFxCharacterDef* pdef, GFxASCharacter* pparent, GFxResourceId id)
    : GFxCharacter(pparent, id)
{
    pDef = pdef;
    GASSERT(pDef);
}

// The bounds slots are emitted with the vftable stored by the constructor above.
// FUNCTION: 0x00943B20 GFxGenericCharacter::GetBounds
// FUNCTION: 0x00943B50 GFxGenericCharacter::GetRectBounds
