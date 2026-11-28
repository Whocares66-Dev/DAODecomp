// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxFontResource.h"
#include "gfx/GFxFontCompactor.h"
#include "gfx/GFxShapeNoStyles.h"
#include "gfx/GContainers.h"
#include "gfx/GStd.h"
#include "gfx/GFxStream.h"

static GFxString GFx_FormatCharRanges(const GTL::garray<GFxCharRange> &ranges)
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

template <class FontType> static GFxString GFx_GetCompactedFontCharRanges(const FontType *pfont)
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

// FUNCTION: 0x00962080 GFx_GetCompactedFontCharRanges<GFxFontDataCompactedSwf>
// FUNCTION: 0x00962250 GFx_GetCompactedFontCharRanges<GFxFontDataCompactedGfx>

// FUNCTION: 0x00962880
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

// FUNCTION: 0x009635C0
GFxString GFxFontDataCompactedSwf::GetCharRanges() const
{
    return GFx_GetCompactedFontCharRanges(this);
}

// FUNCTION: 0x009635E0
GFxString GFxFontDataCompactedGfx::GetCharRanges() const
{
    return GFx_GetCompactedFontCharRanges(this);
}

// FUNCTION: 0x009637A0
void GFxFontData::ReadCodeTable(GFxStream *inArg)
{
    inArg->LogParse("reading code table at offset %d\n", inArg->Tell());

    GASSERT(CodeTable.is_empty());

    if (AreWideCodes())
    {
        for (UPInt iVar = 0, nVar = Glyphs.size(); iVar < nVar; iVar++)
            CodeTable.add(inArg->ReadU16(), (UInt16)iVar);
    }
    else
    {
        for (UPInt iVar = 0, nVar = Glyphs.size(); iVar < nVar; iVar++)
            CodeTable.add(inArg->ReadU8(), (UInt16)iVar);
    }
}

// Builds a GFxShapeNoStyles from a compacted SWF font glyph's contour/edge
// data.
// FUNCTION: 0x009639B0
static GFxShapeCharacterDef *FUN_009639B0(const GFxFontDataCompactedSwf *self, UInt glyphIndex)
{
    if (glyphIndex >= self->CompactedFont.GetNumGlyphs())
        return 0;
    GFxCompactedFont<GPodBVector<UByte, 12> >::GlyphReader dec(&self->Container);
    self->CompactedFont.AcquirePath(glyphIndex, &dec);
    SInt nominal = (SInt)self->CompactedFont.GetNominalSize();
    GFxShapeNoStyles *shape = new GFxShapeNoStyles(0xF2);
    GFxPathPacker path;
    bool hasPath = false;
    while (dec.contours != 0)
    {
        path.Reset();
        path.SetFill0(1);
        path.SetFill1(0);
        path.SetMoveTo((dec.x << 10) / nominal, (dec.y << 10) / nominal, 0);
        while (dec.edges != 0)
        {
            SInt e[5];
            dec.ReadEdge(e);
            if (e[0] == 2)
                path.LineToAbs((e[1] << 10) / nominal, (e[2] << 10) / nominal);
            else
                path.CurveToAbs((e[1] << 10) / nominal, (e[2] << 10) / nominal, (e[3] << 10) / nominal,
                                (e[4] << 10) / nominal);
        }
        if (!path.IsEmpty())
        {
            path.ClosePath();
            shape->AddPath(&path);
            hasPath = true;
        }
        --dec.contours;
        dec.NextContour();
    }
    if (!hasPath)
    {
        delete shape;
        shape = 0;
    }
    return (GFxShapeCharacterDef *)shape;
}

// Builds a GFxShapeNoStyles from a compacted GFX font glyph's contour/edge
// data.
// FUNCTION: 0x00963B50
static GFxShapeCharacterDef *FUN_00963B50(const GFxFontDataCompactedGfx *self, UInt glyphIndex)
{
    if (glyphIndex >= self->CompactedFont.GetNumGlyphs())
        return 0;
    GFxCompactedFont<GPodVector<UByte> >::GlyphReader dec(&self->Container);
    self->CompactedFont.AcquirePath(glyphIndex, &dec);
    SInt nominal = (SInt)self->CompactedFont.GetNominalSize();
    GFxShapeNoStyles *shape = new GFxShapeNoStyles(0xF2);
    GFxPathPacker path;
    bool hasPath = false;
    while (dec.contours != 0)
    {
        path.Reset();
        path.SetFill0(1);
        path.SetFill1(0);
        path.SetMoveTo((dec.x << 10) / nominal, (dec.y << 10) / nominal, 0);
        while (dec.edges != 0)
        {
            SInt e[5];
            dec.ReadEdge(e);
            if (e[0] == 2)
                path.LineToAbs((e[1] << 10) / nominal, (e[2] << 10) / nominal);
            else
                path.CurveToAbs((e[1] << 10) / nominal, (e[2] << 10) / nominal, (e[3] << 10) / nominal,
                                (e[4] << 10) / nominal);
        }
        if (!path.IsEmpty())
        {
            path.ClosePath();
            shape->AddPath(&path);
            hasPath = true;
        }
        --dec.contours;
        dec.NextContour();
    }
    if (!hasPath)
    {
        delete shape;
        shape = 0;
    }
    return (GFxShapeCharacterDef *)shape;
}

// FUNCTION: 0x00964B90
GFxShapeCharacterDef *GFxFontDataCompactedSwf::GetGlyphShape(UInt glyphIndex, UInt glyphSize)
{
    GUNUSED(glyphSize);
    return FUN_009639B0(this, glyphIndex);
}

// FUNCTION: 0x00964BA0
GFxShapeCharacterDef *GFxFontDataCompactedGfx::GetGlyphShape(UInt glyphIndex, UInt glyphSize)
{
    GUNUSED(glyphSize);
    return FUN_00963B50(this, glyphIndex);
}
