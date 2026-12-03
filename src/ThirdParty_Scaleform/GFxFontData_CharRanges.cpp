// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxFontResource.h"
#include "gfx/GFxFontCompactor.h"
#include "gfx/GFxConstShapeNoStyles.h"
#include "gfx/GFxLoadProcess.h"
#include "gfx/GFxMovieDef.h"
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

static __forceinline SInt16 CompactCoordinate(Float coordinate, UInt nominalSize)
{
    return SInt16(coordinate * Float(nominalSize) * 0.0009765625);
}

// Builds compact outlines and metrics from a DefineFont2 or DefineFont3 tag.
// FUNCTION: 0x009629C0
void GFxFontDataCompactedSwf::Read(GFxLoadProcess *load, const GFxTagInfo &tag)
{
    GFxStream *in = load->GetStream();
    bool hasShapes = true;
    GFxTagType tagType = tag.TagType;
    if (tagType != GFxTag_DefineFont2 && tagType != GFxTag_DefineFont3)
        return;

    GFxLoadProcess *loadProcess = load;
    const GFxMovieDefBindStates *bindStates = loadProcess->GetBindStates();
    const GFxFontCompactorParams *params =
        static_cast<const GFxFontCompactorParams *>(bindStates->pFontCompactorParams.GetPtr());
    UInt nominalSize = params->NominalSize;
    bool mergeContours = params->MergeContours;
    GFxFontDataCompactedSwf *self = this;
    GFxFontCompactor::ContainerType *container = &self->Container;
    GFxFontCompactor compactor(container);
    const GFxTagInfo *tagInfo = &tag;
    if (tagInfo->TagType == GFxTag_DefineFont2)
        in->LogParse("reading DefineFont2: ");
    else
        in->LogParse("reading DefineFont3: ");
    UInt hasLayoutBit = in->ReadUInt(1);
    bool layout = hasLayoutBit != 0;
    SetHasLayout(layout);
    UInt shiftJisBit = in->ReadUInt(1);
    bool shiftJis = shiftJisBit != 0;
    in->ReadUInt(1);
    UInt ansiBit = in->ReadUInt(1);
    bool ansi = ansiBit != 0;
    if (shiftJis)
        SetCodePage(FF_CodePage_ShiftJis);
    else if (ansi)
        SetCodePage(FF_CodePage_Ansi);
    else
        SetCodePage(FF_CodePage_Unicode);
    UInt wideOffsetsBit = in->ReadUInt(1);
    bool wideOffsets = wideOffsetsBit != 0;
    UInt wideCodesBit = in->ReadUInt(1);
    SetWideCodes(wideCodesBit != 0);
    UInt italicBit = in->ReadUInt(1);
    SetItalic(italicBit != 0);
    UInt boldBit = in->ReadUInt(1);
    SetBold(boldBit != 0);
    UByte language = in->ReadU8();
    char *name = in->ReadStringWithLength();
    UInt16 glyphCount = in->ReadU16();
    GlyphCount = glyphCount;
    const char *displayName;
    if (in->IsVerboseParse())
    {
        displayName = name ? name : "(none)";
        in->LogParse("  Name = %s, %d glyphs\n", displayName, GlyphCount);
        const char *page = "Unicode";
        if (GetCodePage() == FF_CodePage_ShiftJis)
            page = "ShiftJIS";
        else if (GetCodePage() == FF_CodePage_Ansi)
            page = "ANSI";
        in->LogParse("  HasLayout = %d, CodePage = %s, Italic = %d, Bold = %d\n", layout, page, IsItalic(), IsBold());
        in->LogParse("  LangCode = %d\n", language);
    }

    int base = in->Tell();
    GTL::garray<UInt> offsets;
    int numOffsets = GlyphCount;
    if (GlyphCount > 0)
    {
        UInt first = wideOffsets ? in->ReadU32() : in->ReadU16();
        if (!first)
        {
            hasShapes = false;
            numOffsets = 0;
        }
        else
        {
            offsets.push_back(first);
        }
    }
    UInt codeOffset;
    if (wideOffsets)
    {
        for (int i = 1; i < numOffsets; ++i)
            offsets.push_back(in->ReadU32());
        codeOffset = in->ReadU32();
    }
    else
    {
        for (int i = 1; i < numOffsets; ++i)
            offsets.push_back(in->ReadU16());
        codeOffset = in->ReadU16();
    }

    compactor.StartFont(name, GetFontFlags(), nominalSize, 0, 0, 0);
    GMemory::Free(name);
    if (hasShapes)
    {
        GFxTagType shapeTag = tag.TagType == GFxTag_DefineFont2 ? GFxTag_DefineShape2 : tag.TagType;
        for (UInt i = 0; i < GlyphCount; ++i)
        {
            in->SetPosition(base + offsets[i]);
            UInt bytes;
            if (i + 1 < GlyphCount)
                bytes = offsets[i + 1] - offsets[i];
            else
                bytes = codeOffset - offsets[i];
            compactor.StartGlyph();
            GFxPathAllocator allocator(0x1fe2);
            GFxConstShapeNoStyles shape;
            shape.Read(load, shapeTag, bytes, false, &allocator);
            GFxSwfPathData::PathsIterator paths = shape.GetNativePathsIterator();
            while (!paths.IsFinished())
            {
                if (paths.IsNewShape())
                {
                    paths.Skip();
                    continue;
                }
                GFxSwfPathData::EdgesIterator edges = paths.GetEdgesIterator();
                GPointF move;
                edges.GetMoveXY(&move.x, &move.y);
                compactor.MoveTo(CompactCoordinate(move.x, nominalSize), CompactCoordinate(move.y, nominalSize));
                while (!edges.IsFinished())
                {
                    GFxSwfPathData::EdgesIterator::Edge edge;
                    edges.GetEdge(&edge);
                    if (edge.Curve)
                    {
                        compactor.QuadTo(
                            CompactCoordinate(edge.Cx, nominalSize), CompactCoordinate(edge.Cy, nominalSize),
                            CompactCoordinate(edge.Ax, nominalSize), CompactCoordinate(edge.Ay, nominalSize));
                    }
                    else
                    {
                        compactor.LineTo(CompactCoordinate(edge.Ax, nominalSize),
                                         CompactCoordinate(edge.Ay, nominalSize));
                    }
                }
            }
            compactor.EndGlyph(mergeContours);
        }
        if (int(base + codeOffset) != in->Tell())
            return;
    }
    else
    {
        int pos = base + codeOffset;
        if (pos >= in->GetTagEndPosition())
            return;
        in->SetPosition(pos);
        SetGlyphShapesStripped();
    }

    in->LogParse("reading code table at offset %d\n", in->Tell());
    if (AreWideCodes())
    {
        for (UInt i = 0, count = GlyphCount; i < count; ++i)
            compactor.AssignGlyphCode(i, in->ReadU16());
    }
    else
    {
        for (UInt i = 0, count = GlyphCount; i < count; ++i)
            compactor.AssignGlyphCode(i, in->ReadU8());
    }
    if (layout)
    {
        Float scale = tag.TagType == GFxTag_DefineFont3 ? 0.05f : 1.0f;
        Ascent = in->ReadS16() * scale;
        Descent = in->ReadS16() * scale;
        Leading = in->ReadS16() * scale;
        compactor.SetFontMetrics(SInt(Ascent) * SInt(nominalSize) / 1024, SInt(Descent) * SInt(nominalSize) / 1024,
                                 SInt(Leading) * SInt(nominalSize) / 1024);
        if (in->IsVerboseParse())
            in->LogParse("  Ascent = %d, Descent = %d, Leading = %d\n", (int)Ascent, (int)Descent, (int)Leading);
        for (UInt i = 0, n = GlyphCount; i < n; ++i)
        {
            int advance = int(in->ReadU16() * scale) * int(nominalSize) / 1024;
            compactor.SetAdvance(i, SInt16(advance));
        }
        GRectF bounds;
        for (UInt i = 0, n = GlyphCount; i < n; ++i)
            in->ReadRect(&bounds);
        const int pairs = in->ReadU16();
        if (in->IsVerboseParse())
            in->LogParse("  KerningCount = %d\n", pairs);
        for (int i = 0; i < pairs; ++i)
        {
            UInt16 left, right;
            if (AreWideCodes())
            {
                left = in->ReadU16();
                right = in->ReadU16();
            }
            else
            {
                left = in->ReadU8();
                right = in->ReadU8();
            }
            Float adjustment = in->ReadS16() * scale;
            if (in->IsVerboseParse())
                in->LogParse("     Pair: %d - %d,\tadj = %d\n", left, right, int(adjustment));
            compactor.AddKerningPair(left, right, int(adjustment) * int(nominalSize) / 1024);
        }
    }
    compactor.EndFont();
    CompactedFont.AcquireFont(0);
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
static GFxShapeBase *FUN_009639B0(const GFxFontDataCompactedSwf *self, UInt glyphIndex)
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
    return shape;
}

// Builds a GFxShapeNoStyles from a compacted GFX font glyph's contour/edge
// data.
// FUNCTION: 0x00963B50
static GFxShapeBase *FUN_00963B50(const GFxFontDataCompactedGfx *self, UInt glyphIndex)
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
    return shape;
}

// FUNCTION: 0x00964B90
GFxShapeBase *GFxFontDataCompactedSwf::GetGlyphShape(UInt glyphIndex, UInt glyphSize)
{
    GUNUSED(glyphSize);
    return FUN_009639B0(this, glyphIndex);
}

// FUNCTION: 0x00964BA0
GFxShapeBase *GFxFontDataCompactedGfx::GetGlyphShape(UInt glyphIndex, UInt glyphSize)
{
    GUNUSED(glyphSize);
    return FUN_00963B50(this, glyphIndex);
}
