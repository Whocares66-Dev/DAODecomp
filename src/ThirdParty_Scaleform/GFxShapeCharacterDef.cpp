// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxShapeCharacterDef.h"
#include "gfx/GFxCharacter.h"

// Returns MakeTypeCode(RT_ShapeDef) == 0x8500 for GFxShapeCharacterDef /
// GFxConstShapeCharacterDef slot 2.
// FUNCTION: 0x009106F0
UInt GFxShapeCharacterDef::GetResourceTypeCode() const
{
    return MakeTypeCode(RT_ShapeDef);
}

// FUNCTION: 0x00910930
void GFxShapeCharacterDef::vf09_00910930(const GRectF *bounds)
{
    shape.vf02_00455850(bounds);
}

// FUNCTION: 0x00910950
UInt GFxShapeCharacterDef::vf19_00910950() const
{
    return shape.vf17();
}

// FUNCTION: 0x00910960
void GFxShapeCharacterDef::vf20_00910960(UInt *a, UInt *b) const
{
    shape.vf18(a, b);
}

// FUNCTION: 0x00918320
GRectF GFxShapeCharacterDef::GetRectBoundsLocal() const
{
    GRectF bounds;
    shape.vf01_00948970(&bounds);
    return bounds;
}

// FUNCTION: 0x00948CF0
bool GFxShapeCharacterDef::vf14_00948CF0(const GFxShapeCharacterDef *other) const
{
    return shape.FUN_00947F50(*const_cast<GFxShapeCharacterDef *>(other)->vf15_00818630());
}

// FUNCTION: 0x0095B9C0
GFxCharacter *GFxShapeCharacterDef::CreateCharacterInstance(GFxASCharacter *parent, GFxResourceId id, GFxMovieDefImpl *)
{
    return new GFxGenericCharacter(this, parent, id);
}

// FUNCTION: 0x0094D0A0
void GFxShapeCharacterDef::SetToImage(GFxImageResource *image, bool bilinear)
{
    shape.SetToImage(image, bilinear);
}

// FUNCTION: 0x00948CD0
void GFxShapeCharacterDef::vf11_00948CD0(GRectF *out) const
{
    shape.FUN_009482B0(out);
}

// FUNCTION: 0x00948CE0
UInt32 GFxShapeCharacterDef::vf13_00948CE0() const
{
    return shape.ComputeGeometryHash();
}

// FUNCTION: 0x0094D0B0
bool GFxShapeCharacterDef::DefPointTestLocal(const GPointF &pt, bool testShape, const GFxCharacter *pinst) const
{
    return shape.GFxShapeNoStyles::PointTestLocal(pt, testShape, pinst);
}
