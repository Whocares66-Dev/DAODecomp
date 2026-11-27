// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/Text/GFxTextHighlight.h"

// FUNCTION: 0x009DBE60
bool GFxTextHighlighterPosIterator::IsFinished() const
{
    return CurGlyphIndex >= NumGlyphs;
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
