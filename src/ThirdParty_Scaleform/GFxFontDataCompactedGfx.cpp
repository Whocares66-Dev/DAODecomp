// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxFontCompactor.h"
#include "gfx/GFxFontResource.h"

// The contiguous container's advance, read in place by the font data's own method.
template <> inline Float GFxCompactedFont<GPodVector<UByte> >::GetAdvance(UInt glyphIndex) const
{
    UInt pos = GlyphTableOffset + glyphIndex * 8 + 2;
    UInt next = pos + 1;
    const GPodVector<UByte> &bytes = *Decoder.Data;
    UInt high = bytes[next];
    UInt low = bytes[pos];
    return Float(UInt(SInt16((high << 8) | low)));
}

// FUNCTION: 0x00960150
GFxFontDataCompactedGfx::~GFxFontDataCompactedGfx()
{
}

// FUNCTION: 0x009601C0
Float GFxFontDataCompactedGfx::GetAdvance(UInt glyphIndex) const
{
    if (glyphIndex == (UInt)-1)
        return 512.0f;
    return (Float)(CompactedFont.GetAdvance(glyphIndex) * 1024.0 / (Float)CompactedFont.NominalSize);
}

// FUNCTION: 0x00960230
Float GFxFontDataCompactedGfx::GetKerningAdjustment(UInt lastCode, UInt thisCode) const
{
    return (Float)(CompactedFont.GetKerningAdjustment(lastCode, thisCode) * 1024.0 / (Float)CompactedFont.NominalSize);
}

// FUNCTION: 0x009610A0
Float GFxFontDataCompactedGfx::GetGlyphWidth(UInt glyphIndex) const
{
    if (glyphIndex == (UInt)-1)
        return 512.0f;
    UInt nominal = CompactedFont.NominalSize;
    double width = CompactedFont.GetGlyphWidth(glyphIndex) * 1024.0;
    Float denominator = (Float)nominal;
    return (Float)(width / denominator);
}

// FUNCTION: 0x009610F0
Float GFxFontDataCompactedGfx::GetGlyphHeight(UInt glyphIndex) const
{
    if (glyphIndex == (UInt)-1)
        return 1024.0f;
    UInt nominal = CompactedFont.NominalSize;
    return CompactedFont.GetGlyphHeight(glyphIndex) * 1024.0f / nominal;
}

// FUNCTION: 0x009615F0
static GRectF *ScaleGlyphBounds(const GFxFontDataCompactedGfx *font, UInt glyphIndex, GRectF *prect)
{
    if (glyphIndex != (UInt)-1 && glyphIndex < font->CompactedFont.NumGlyphs)
    {
        font->CompactedFont.GetGlyphBounds(glyphIndex, prect);
    }
    else
    {
        prect->Left = 0.0f;
        prect->Top = 0.0f;
        prect->Right = 512.0f;
        prect->Bottom = 1024.0f;
    }
    Float nominal = (Float)font->CompactedFont.NominalSize;
    prect->Left = (Float)(prect->Left * 1024.0 / nominal);
    prect->Top = (Float)(prect->Top * 1024.0 / nominal);
    prect->Right = (Float)(prect->Right * 1024.0 / nominal);
    prect->Bottom = (Float)(prect->Bottom * 1024.0 / nominal);
    return prect;
}

// FUNCTION: 0x00961B70
GRectF &GFxFontDataCompactedGfx::GetGlyphBounds(UInt glyphIndex, GRectF *prect) const
{
    return *ScaleGlyphBounds(this, glyphIndex, prect);
}

// FUNCTION: 0x0095E7C0
bool GFxFontDataCompactedGfx::HasVectorOrRasterGlyphs() const
{
    return CompactedFont.NumGlyphs != 0;
}

// FUNCTION: 0x009601B0
int GFxFontDataCompactedGfx::GetGlyphIndex(UInt16 code)
{
    return CompactedFont.GetGlyphIndex(code);
}

GFxTextureGlyphData *GFxFontDataCompactedGfx::GetTextureGlyphData() const
{
    return pTGData;
}

void GFxFontDataCompactedGfx::SetTextureGlyphData(GFxTextureGlyphData *ptextureGlyphData)
{
    pTGData = ptextureGlyphData;
}

// FUNCTION: 0x00424040
UInt GFxFontDataCompactedGfx::GetGlyphShapeCount() const
{
    return CompactedFont.NumGlyphs;
}

// FUNCTION: 0x00874E40
const char *GFxFontDataCompactedGfx::GetName() const
{
    return CompactedFont.GetName();
}
