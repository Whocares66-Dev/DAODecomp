// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxFontCompactor.h"
#include "gfx/GStd.h"
#include "gfx/GContainers.h"

static GFxString GFx_FormatCharRanges(const GTL::garray<GFxCharRange>& ranges)
{
    GFxString str;
    char buf[512];
    int count = 0;
    UInt16 start = 0;
    UInt i = 0;
    bool closed = true;
    for (; i < ranges.size(); ++i)
    {
        if (i == 0)
        {
            start = ranges[0].Start;
            closed = false;
        }
        else
        {
            UInt16 prevEnd = ranges[i - 1].End;
            if ((int)ranges[i].Start > (int)prevEnd + 1)
            {
                if (start == prevEnd)
                    gfc_sprintf(buf, sizeof(buf), "0x%x", start);
                else
                    gfc_sprintf(buf, sizeof(buf), "0x%x-0x%x", start, prevEnd);
                if (count != 0)
                    str += ", ";
                str += buf;
                ++count;
                closed = true;
                if (count > 4)
                    break;
                start = ranges[i].Start;
                closed = false;
            }
        }
    }
    if (!closed)
    {
        gfc_sprintf(buf, sizeof(buf), "0x%x-0x%x", start, ranges[ranges.size() - 1].End);
        if (count != 0)
            str += ", ";
        str += buf;
    }
    if (i < ranges.size())
        str += " (truncated)";
    return str;
}

// Collects, sorts, and formats the character ranges of a compacted GFX font.
// FUNCTION: 0x00962250
template<class FontType>
static GFxString GFx_GetCompactedFontCharRanges(const FontType* pfont)
{
    GTL::garray<GFxCharRange> ranges;
    UInt16 first = 0;
    UInt16 last = 0;
    bool started = false;
    UInt i = 0;
    while (i < pfont->GetGlyphShapeCount())
    {
        if (!started)
        {
            first = pfont->GetGlyphCode(i);
            started = true;
        }
        else if (last != pfont->GetGlyphCode(i) - 1)
        {
            ranges.push_back(GFxCharRange(first, last));
            started = false;
            continue;
        }
        last = pfont->GetGlyphCode(i);
        ++i;
    }
    if (started)
    {
        ranges.push_back(GFxCharRange(first, last));
    }
    GAlg::QuickSort(ranges, GFxCharRangeLess());
    return GFx_FormatCharRanges(ranges);
}

GFxString GFxFontDataCompactedGfx::GetCharRanges() const
{
    return GFx_GetCompactedFontCharRanges(this);
}
