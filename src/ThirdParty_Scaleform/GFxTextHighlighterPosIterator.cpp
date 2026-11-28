// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/Text/GFxTextHighlight.h"

// FUNCTION: 0x009DBE60
bool GFxTextHighlighterPosIterator::IsFinished() const
{
    return CurGlyphIndex >= NumGlyphs;
}

// FUNCTION: 0x009DC060
void GFxTextHighlightInfo::Append(const GFxTextHighlightInfo &other)
{
    if (other.HasUnderlineStyle())
        SetUnderlineStyle(other.GetUnderlineStyle());
    if (other.HasBackgroundColor())
    {
        const GColor color = other.BackgroundColor;
        Flags |= Flag_Background;
        BackgroundColor = color;
    }
    if (other.HasTextColor())
    {
        const GColor color = other.TextColor;
        Flags |= Flag_TextColor;
        TextColor = color;
    }
    if (other.HasUnderlineColor())
    {
        const GColor color = other.UnderlineColor;
        Flags |= Flag_UnderlineColor;
        UnderlineColor = color;
    }
}

// FUNCTION: 0x009DC3F0
void GFxTextHighlighterPosIterator::operator+=(UPInt amount)
{
    if (!IsFinished() && amount > 0)
    {
        CurGlyphIndex += amount;
        InitCurDesc();
    }
}
