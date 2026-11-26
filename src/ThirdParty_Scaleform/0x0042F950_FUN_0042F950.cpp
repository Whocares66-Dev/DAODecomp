#include "gfx/GFxFontCompactor.h"

// Returns the glyph shape count at +0x7C (GFxFontDataCompactedSwf vftable slot 13, folded with GFxASCharacter::GetBlendMode slot 4).
// FUNCTION: 0x0042F950
UInt GFxFontDataCompactedSwf::GetGlyphShapeCount() const
{
    return pad7C;
}
