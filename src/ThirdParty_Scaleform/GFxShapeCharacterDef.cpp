// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxShapeCharacterDef.h"
#include "gfx/GFxCharacter.h"

// Shared with GFxConstShapeCharacterDef::GetBoundsLocal (0x00918370).
GRectF GFxShapeCharacterDef::GetBoundsLocal() const
{
    return shape.Bound;
}

// Shared with every constant-zero virtual (0x004137B0).
UInt GFxShapeCharacterDef::GetVersion() const
{
    return 0;
}

// FUNCTION: 0x00948CD0
void GFxShapeCharacterDef::vf11_00948CD0(GRectF *out) const
{
    shape.ComputeBoundImpl(out);
}

// FUNCTION: 0x00948CE0
UInt32 GFxShapeCharacterDef::vf13_00948CE0() const
{
    return shape.ComputeGeometryHash();
}

// Shared with every getter of the shape member's address (0x00818630).
GFxShapeWithStyles *GFxShapeCharacterDef::vf15_00818630()
{
    return &shape;
}

// FUNCTION: 0x00948CF0
bool GFxShapeCharacterDef::vf14_00948CF0(const GFxShapeCharacterDef *other) const
{
    return shape.GetBoundsAndCounts(*const_cast<GFxShapeCharacterDef *>(other)->vf15_00818630());
}

const GFxShapeWithStyles *GFxShapeCharacterDef::vf16_00818630() const
{
    return &shape;
}

// Shared with GFxConstShapeCharacterDef's slot 17 (0x00945EB0).
void *GFxShapeCharacterDef::vf17_00945EB0() const
{
    return shape.GetPathsIterator();
}

// Shared with GFxConstShapeCharacterDef's slot 18 (0x00910940).
const UByte *GFxShapeCharacterDef::vf18_00910940() const
{
    return shape.vf16();
}

// FUNCTION: 0x0094C4A0
void GFxShapeCharacterDef::vf12_0094C4A0(int value, Float amount)
{
    shape.MakeCompoundShapeImpl(reinterpret_cast<GCompoundShape *>(value), amount);
}

// FUNCTION: 0x0094C4C0
void GFxShapeCharacterDef::vf10_0094C4C0(Float masterScale, const GFxRenderConfig &config)
{
    shape.PreTessellate(masterScale, config, 100.0f);
}

// FUNCTION: 0x0094D0A0
void GFxShapeCharacterDef::SetToImage(GFxImageResource *image, bool bilinear)
{
    shape.SetToImage(image, bilinear);
}

// FUNCTION: 0x0094D0B0
bool GFxShapeCharacterDef::DefPointTestLocal(const GPointF &pt, bool testShape, const GFxCharacter *pinst) const
{
    return shape.PointTestLocal(pt, testShape, pinst);
}

// FUNCTION: 0x0094D0C0
void GFxShapeCharacterDef::Display(GFxDisplayContext &context, GFxCharacter *inst)
{
    shape.Display(context, inst);
}

// FUNCTION: 0x0095B9C0
GFxCharacter *GFxShapeCharacterDef::CreateCharacterInstance(GFxASCharacter *parent, GFxResourceId id, GFxMovieDefImpl *)
{
    return new GFxGenericCharacter(this, parent, id);
}

// Shared ICF stub (0x0095B9C0).
GFxCharacter *GFxCharacterDef::CreateCharacterInstance(GFxASCharacter *parent, GFxResourceId id, GFxMovieDefImpl *)
{
    return new GFxGenericCharacter(this, parent, id);
}
