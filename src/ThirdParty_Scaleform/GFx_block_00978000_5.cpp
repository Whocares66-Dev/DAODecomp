// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxFontGlyphPacker.h"

// Builds and packs glyph records for fonts without existing texture data.
// From src/ThirdParty_Scaleform/0x0097AB80_FUN_0097AB80.cpp
// FUNCTION: 0x0097AB80
void GFxFontGlyphPacker::Generate(const GTL::garray<GFxFontResource *> &fonts)
{
    UInt i = 0;
    UInt total = 0;
    for (; i < fonts.size(); ++i)
    {
        GFxFontResource *font = fonts[i];
        if (!font->GetTextureGlyphData() && (!pFontPackParams->GetGlyphCountLimit() ||
                                             (int)font->GetGlyphShapeCount() <= pFontPackParams->GetGlyphCountLimit()))
            total += fonts[i]->GetGlyphShapeCount();
    }
    GTL::garray<GlyphInfo> glyphs;
    glyphs.reserve(total);
    GlyphGeometryHash.clear();
    for (i = 0; i < fonts.size(); ++i)
    {
        GFxFontResource *font = fonts[i];
        if (!font->GetTextureGlyphData() && (!pFontPackParams->GetGlyphCountLimit() ||
                                             (int)font->GetGlyphShapeCount() <= pFontPackParams->GetGlyphCountLimit()))
            CreateTextureGlyphData(&glyphs, fonts[i]);
    }
    UInt n = packGlyphRects(&glyphs);
    generateTextures(&glyphs, n);
}
