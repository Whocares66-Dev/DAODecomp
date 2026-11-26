// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxFontGlyphPacker.h"

// FUNCTION: 0x00979F50 std::ghash_set::add
void GFxFontGlyphPacker::generateGlyphInfo(GTL::garray<GlyphInfo>* glyphs, GFxFontResource* f)
{
    GlyphGeometryKey k;
    GlyphGeometryHash.set(k, 0);
}
