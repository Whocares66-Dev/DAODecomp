// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxFontCompactor.h"

extern void __cdecl FUN_0095EFC0(GTL::garray<GFxCharRange>* arr, GFxCharRangeLess less, int dummy);
extern GFxString __cdecl GFx_FormatCharRanges(const GTL::garray<GFxCharRange>& ranges);

static GFxString FUN_00962250(const GFxFontDataCompactedGfx* self)
{
    GTL::garray<GFxCharRange> ranges;
    UInt16 start = 0;
    UInt16 end = 0;
    bool open = false;
    for (UInt i = 0; i < self->GetGlyphShapeCount(); )
    {
        UInt16 code = self->GetGlyphCode(i);
        if (!open)
        {
            start = code;
            open = true;
            end = self->GetGlyphCode(i);
            ++i;
        }
        else if ((int)end == (int)code - 1)
        {
            end = self->GetGlyphCode(i);
            ++i;
        }
        else
        {
            ranges.push_back(GFxCharRange(start, end));
            open = false;
        }
    }
    if (open)
        ranges.push_back(GFxCharRange(start, end));
    GFxCharRangeLess less;
    FUN_0095EFC0(&ranges, less, 0);
    return GFx_FormatCharRanges(ranges);
}

// Formats the character ranges of this compacted GFX font as a string.
// FUNCTION: 0x009635E0
GFxString GFxFontDataCompactedGfx::GetCharRanges() const
{
    return FUN_00962250(this);
}
