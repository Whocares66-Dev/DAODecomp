// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxFontCompactor.h"
#include "gfx/GFxFontResource.h"

// Shared ICF stub folded to 0x0042F950.
// FUNCTION: 0x0042F950
UInt GFxFontDataCompactedSwf::GetGlyphShapeCount() const
{
    return GlyphCount;
}

// FUNCTION: 0x0095DD90
bool GFxFontDataCompactedSwf::HasVectorOrRasterGlyphs() const
{
    return GlyphCount != 0;
}

// FUNCTION: 0x00960060
GFxFontDataCompactedSwf::~GFxFontDataCompactedSwf()
{
}

// FUNCTION: 0x009600B0
int GFxFontDataCompactedSwf::GetGlyphIndex(UInt16 code)
{
    return CompactedFont.GetGlyphIndex(code);
}

// FUNCTION: 0x009600C0
Float GFxFontDataCompactedSwf::GetAdvance(UInt glyphIndex) const
{
    if (glyphIndex != (UInt)-1 && glyphIndex < CompactedFont.NumGlyphs)
        return (Float)(CompactedFont.GetAdvance(glyphIndex) * 1024.0 / (Float)CompactedFont.NominalSize);
    return 512.0f;
}

// FUNCTION: 0x00960110
Float GFxFontDataCompactedSwf::GetKerningAdjustment(UInt lastCode, UInt thisCode) const
{
    double adjustment = CompactedFont.GetKerningAdjustment(lastCode, thisCode) * 1024.0;
    Float nominal = (Float)(UInt)CompactedFont.NominalSize;
    return (Float)(adjustment / nominal);
}

// FUNCTION: 0x00960F70
Float GFxFontDataCompactedSwf::GetGlyphWidth(UInt glyphIndex) const
{
    if (glyphIndex != (UInt)-1 && glyphIndex < CompactedFont.NumGlyphs)
    {
        UInt nominal = CompactedFont.NominalSize;
        long double width = CompactedFont.GetGlyphWidth(glyphIndex);
        width *= 1024.0;
        Float denominator = (Float)nominal;
        return (Float)(width / denominator);
    }
    return 512.0f;
}

// FUNCTION: 0x00960FC0
Float GFxFontDataCompactedSwf::GetGlyphHeight(UInt glyphIndex) const
{
    if (glyphIndex != (UInt)-1 && glyphIndex < CompactedFont.NumGlyphs)
    {
        UInt nominal = CompactedFont.NominalSize;
        long double height = CompactedFont.GetGlyphHeight(glyphIndex);
        height *= 1024.0;
        Float denominator = (Float)nominal;
        return (Float)(height / denominator);
    }
    return 1024.0f;
}

// FUNCTION: 0x00961570
static GRectF *ScaleGlyphBounds(const GFxFontDataCompactedSwf *font, UInt glyphIndex, GRectF *prect)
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

// FUNCTION: 0x009619F0
GRectF &GFxFontDataCompactedSwf::GetGlyphBounds(UInt glyphIndex, GRectF *prect) const
{
    return *ScaleGlyphBounds(this, glyphIndex, prect);
}

// (same body as 0x009601A0, annotated on FeslUnknown_0041F960::GetStatus)
GFxTextureGlyphData *GFxFontDataCompactedSwf::GetTextureGlyphData() const
{
    return pTGData;
}

void GFxFontDataCompactedSwf::SetTextureGlyphData(GFxTextureGlyphData *ptextureGlyphData)
{
    pTGData = ptextureGlyphData;
}

const char *GFxFontDataCompactedSwf::GetName() const
{
    return CompactedFont.GetName();
}
