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
