// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxFontResource.h"
#include "gfx/GContainers.h"
#include "gfx/GStd.h"

struct GFxCharRange
{
    UInt16 Start;
    UInt16 End;
    GFxCharRange() {}
    GFxCharRange(UInt16 s, UInt16 e) : Start(s), End(e) {}
};

struct GFxCharRangeLess
{
    bool operator()(const GFxCharRange& a, const GFxCharRange& b) const
    {
        return a.Start < b.Start;
    }
};

// Formats sorted character code ranges into a comma-separated hex string (truncated after 5 ranges).
// FUNCTION: 0x0095E650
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

GFxString GFxFontData::GetCharRanges() const
{
    UInt16 last = 0;
    GTL::garray<GFxCharRange> ranges;
    GTL::ghash_identity<UInt16, UInt16>::const_iterator it = CodeTable.begin();
    UInt first = 0;
    bool started = false;
    while (!it.is_end())
    {
        UInt16 c = it->first;
        if (!started)
        {
            first = c;
            started = true;
        }
        else if (last != c - 1)
        {
            ranges.push_back(GFxCharRange((UInt16)first, last));
            started = false;
            continue;
        }
        last = c;
        ++it;
    }
    if (started)
    {
        ranges.push_back(GFxCharRange((UInt16)first, last));
    }
    GAlg::QuickSort(ranges, GFxCharRangeLess());
    return GFx_FormatCharRanges(ranges);
}
