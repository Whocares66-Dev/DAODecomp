// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxFontResource.h"
#include "gfx/GFxStream.h"
#include "gfx/GFxLog.h"
#include "gfx/GFxShape.h"
#include "gfx/GFxShapeCharacterDef.h"
#include "gfx/GMath.h"
#include "gfx/GStd.h"
#include "gfx/GFile.h"
#include "gfx/GFxLoadProcess.h"
#include "gfx/GFxConstShapeNoStyles.h"
#include "gfx/GFxSystemFontResourceKey.h"
#include "gfx/GContainers.h"
#include "gfx/GFxFontCompactor.h"
#include "gfx/GFxMovieDef.h"
#include "gfx/GFxShapeNoStyles.h"
#include "gfx/GFxPathDataStorage.h"
#include "gfx/GFxString.h"
#include "ResourceHandle.h"

static const unsigned char g_gfxEdgeTypeBits[16] = {1, 2, 1, 2, 1, 2, 3, 4, 2, 3, 4, 5, 6, 7, 8, 9};

template <> __forceinline UInt GFxPathDataDecoder<GPodVector<UByte> >::ReadSInt15(UInt offset, SInt *out) const
{
    const SByte *cur = reinterpret_cast<const SByte *>(&(*Data)[offset]);
    SInt low = *cur;
    if (!(low & 1))
    {
        *out = low >> 1;
        return 1;
    }
    *out = (static_cast<SByte>((*Data)[offset + 1]) << 7) | ((low >> 1) & 0x7f);
    return 2;
}

// The contiguous container reads its 15-bit counts inline.
template <> inline UInt GFxPathDataDecoder<GPodVector<UByte> >::ReadUInt15(UInt pos, UInt *value) const
{
    UInt first = (*Data)[pos];
    if (!(first & 1))
    {
        *value = first >> 1;
        return 1;
    }
    *value = ((*Data)[pos + 1] << 7) | (first >> 1);
    return 2;
}

// The same code as the contiguous reader's GetBounds (0x0095F310); the linker
// keeps one copy.
template <>
inline __declspec(noinline) void GFxCompactedFont<GPodBVector<UByte, 12> >::GlyphReader::GetBounds(GRectF *bounds) const
{
    Float values[4];
    values[0] = Float(x1);
    values[1] = Float(y1);
    values[2] = Float(x2);
    values[3] = Float(y2);
    bounds->Left = values[0];
    bounds->Top = values[1];
    bounds->Right = values[2];
    bounds->Bottom = values[3];
}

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

template <> UInt GFxCompactedFont<GPodVector<UByte> >::AcquireFont(UInt startPos);

// Shared ICF stub folded to 0x0042F950.
// FUNCTION: 0x0042F950
UInt GFxFontDataCompactedSwf::GetGlyphShapeCount() const
{
    return GlyphCount;
}

// FUNCTION: 0x0095DD70
Float GFxTextureGlyphData::GetTextureGlyphScale() const
{
    return GFxFontPackParams::GlyphBoundBox / PackTextureConfig.NominalSize;
}

// FUNCTION: 0x0095DD90
bool GFxFontDataCompactedSwf::HasVectorOrRasterGlyphs() const
{
    return GlyphCount != 0;
}

template <> UInt GFxCompactedFont<GPodVector<UByte> >::AcquireFont(UInt startPos);

template <> UInt GFxCompactedFont<GPodBVector<UByte, 12> >::AcquireFont(UInt startPos);

template <> void GFxCompactedFont<GPodVector<UByte> >::GlyphReader::ReadEdge(SInt *edge);

template <> void GFxCompactedFont<GPodVector<UByte> >::AcquirePath(UInt glyphIndex, GlyphReader *reader) const;

template <> void GFxCompactedFont<GPodVector<UByte> >::GetGlyphBounds(UInt glyphIndex, GRectF *prect) const;

template <> void GFxCompactedFont<GPodBVector<UByte, 12> >::GlyphReader::ReadEdge(SInt *edge);

template <> void GFxCompactedFont<GPodBVector<UByte, 12> >::AcquirePath(UInt glyphIndex, GlyphReader *reader) const;

template <> void GFxCompactedFont<GPodBVector<UByte, 12> >::GetGlyphBounds(UInt glyphIndex, GRectF *prect) const;

template <> Float GFxCompactedFont<GPodVector<UByte> >::GetGlyphHeight(UInt glyphIndex) const;

template <> Float GFxCompactedFont<GPodVector<UByte> >::GetGlyphWidth(UInt glyphIndex) const;

template <> Float GFxCompactedFont<GPodBVector<UByte, 12> >::GetGlyphHeight(UInt glyphIndex) const;

template <> Float GFxCompactedFont<GPodBVector<UByte, 12> >::GetGlyphWidth(UInt glyphIndex) const;

template <> UInt GFxPathDataDecoder<GPodVector<UByte> >::ReadEdge(UInt pos, SInt *out) const;

template <> UInt GFxPathDataDecoder<GPodBVector<UByte, 12> >::ReadEdge(UInt pos, SInt *out) const;

template <> void GFxCompactedFont<GPodVector<UByte> >::GlyphReader::ReadGlyph(UInt start);

template <> void GFxCompactedFont<GPodVector<UByte> >::GlyphReader::GetBounds(GRectF *bounds) const;

template <> void GFxCompactedFont<GPodVector<UByte> >::GlyphReader::ReadBounds(UInt start);

template <> void GFxCompactedFont<GPodBVector<UByte, 12> >::GlyphReader::ReadBounds(UInt start);

template <> SInt GFxCompactedFont<GPodVector<UByte> >::GetGlyphIndex(UInt16 code) const;

template <> Float GFxCompactedFont<GPodBVector<UByte, 12> >::GetKerningAdjustment(UInt lastCode, UInt thisCode) const;

template <> Float GFxCompactedFont<GPodBVector<UByte, 12> >::GetAdvance(UInt glyphIndex) const;

template <> SInt GFxCompactedFont<GPodBVector<UByte, 12> >::GetGlyphIndex(UInt16 code) const;

template <> UInt GFxPathDataDecoder<GPodVector<UByte> >::ReadRawEdge(UInt pos, UByte *out) const;

template <> void GFxCompactedFont<GPodVector<UByte> >::GlyphReader::NextContour();

template <> UInt GFxPathDataDecoder<GPodVector<UByte> >::ReadUInt30(UInt offset, UInt *result) const;

template <> void GFxCompactedFont<GPodBVector<UByte, 12> >::GlyphReader::NextContour();

// FUNCTION: 0x0095DDA0 std::ghash_node<GFxResourceId,GFxResourcePtr<GFxImageResource>,std::gfixed_size_hash<GFxResourceId> >::operator=

static __forceinline UInt ReadCompactSInt15(const GPodVector<UByte> &bytes, UInt pos, SInt &value)
{
    const SByte *current = reinterpret_cast<const SByte *>(&bytes[pos]);
    SInt first = *current;
    if (!(first & 1))
    {
        value = first >> 1;
        return 1;
    }
    value = (SInt(SByte(bytes[pos + 1])) << 7) | ((first >> 1) & 0x7f);
    return 2;
}

// FUNCTION: 0x0095DDF0 GFxPathDataDecoder<GPodBVector<unsigned char,12> >::ReadUInt32fixlen

static __forceinline GFxCompactedFont<GPodVector<UByte> >::WidthBounds ReadContiguousWidthBounds(
    const GFxCompactedFont<GPodVector<UByte> > *self, UInt glyphIndex)
{
    GFxCompactedFont<GPodVector<UByte> >::WidthBounds bounds;
    GFxCompactedFont<GPodVector<UByte> >::GlyphReader reader(self->Decoder.Data);
    UInt pos = self->GlyphTableOffset + glyphIndex * 8;
    reader.ReadBounds(self->Decoder.ReadUInt32fixlen(pos + 4));
    if (reader.x1 >= reader.x2 || reader.y1 >= reader.y2)
    {
        bounds.left = 0;
        const UByte *advance = self->Decoder.Data->data() + pos + 2;
        bounds.right = SInt16((advance[1] << 8) | advance[0]);
    }
    else
    {
        bounds.left = reader.x1;
        bounds.right = reader.x2;
    }
    return bounds;
}

enum
{
    GFx_CompactedFontBufSize = 4096
};

// Reads size bytes of the stream into data through the buffer buf.
static __forceinline void GFx_ReadCompactedFontData(GPodVector<UByte> &data, GFxStream *in, UInt size, UByte *buf)
{
    data.capacity(size);
    int total = 0;
    do
    {
        int count = (int)(size - total) > GFx_CompactedFontBufSize ? GFx_CompactedFontBufSize : size - total;
        int read = in->ReadToBuffer(buf, count);
        total += read;
        if (read > 0)
        {
            const UByte *pend = buf + GFx_CompactedFontBufSize; // HACK(0x00961A10)
            for (int i = 0; i < read; ++i)
                data.push_back(pend[i - GFx_CompactedFontBufSize]); // HACK(0x00961A10)
        }
        if (read != count)
        {
            in->LogError("Could not read tag DefineCompactedFont. Broken gfx file.\n");
            break;
        }
    } while (total < (int)size);
}

GFxSystemFontResourceKeyInterface g_GFxSystemFontResourceKeyInterface;

static __forceinline SInt16 CompactCoordinate(Float coordinate, UInt nominalSize)
{
    return SInt16(coordinate * Float(nominalSize) * 0.0009765625);
}

// FUNCTION: 0x0095DE70
template <class ContainerType> UInt GFxPathDataDecoder<ContainerType>::ReadSInt15(UInt pos, SInt *value) const
{
    SInt first = SByte(Data->valueAt(pos));
    if (!(first & 1))
    {
        *value = first >> 1;
        return 1;
    }
    *value = (SInt(SByte(Data->valueAt(pos + 1))) << 7) | ((first >> 1) & 0x7f);
    return 2;
}

// FUNCTION: 0x0095DEE0
template <class ContainerType> UInt GFxPathDataDecoder<ContainerType>::ReadUInt30(UInt pos, UInt *v) const
{
    UInt t = Data->valueAt(pos);
    switch (t & 3)
    {
    case 0:
        *v = t >> 2;
        return 1;
    case 1:
        *v = (t >> 2) | (UInt(Data->valueAt(pos + 1)) << 6);
        return 2;
    case 2:
        *v = (t >> 2) | (UInt(Data->valueAt(pos + 1)) << 6) | (UInt(Data->valueAt(pos + 2)) << 14);
        return 3;
    default:
        *v = (t >> 2) | (UInt(Data->valueAt(pos + 1)) << 6) | (UInt(Data->valueAt(pos + 2)) << 14) |
             (UInt(Data->valueAt(pos + 3)) << 22);
        return 4;
    }
}

// FUNCTION: 0x0095E000
template <> void GFxCompactedFont<GPodBVector<UByte, 12> >::GlyphReader::NextContour()
{
    if (contours)
    {
        pos += PathDecoder.ReadSInt15(pos, &x);
        pos += PathDecoder.ReadSInt15(pos, &y);
        pos += PathDecoder.ReadUInt30(pos, &edges);
        edgePos = pos;
        inlineEdges = true;
        if (edges & 1)
        {
            UInt offset = edges >> 1;
            edgePos = offset;
            edgePos += PathDecoder.ReadUInt30(offset, &edges);
            inlineEdges = false;
        }
        edges >>= 1;
    }
}

// FUNCTION: 0x0095E070
template <> UInt GFxPathDataDecoder<GPodVector<UByte> >::ReadUInt30(UInt offset, UInt *result) const
{
    const GPodVector<UByte> &bytes = *Data;
    unsigned char first = bytes[offset];
    switch (first & 3)
    {
    case 0:
        *result = first >> 2;
        return 1;
    case 1:
        *result = (bytes[offset + 1] << 6) | (first >> 2);
        return 2;
    case 2: {
        unsigned upper = (bytes[offset + 2] << 8) | bytes[offset + 1];
        *result = (upper << 6) | (first >> 2);
        return 3;
    }
    default: {
        unsigned upper = (bytes[offset + 3] << 16) | (bytes[offset + 2] << 8) | bytes[offset + 1];
        *result = (upper << 6) | (first >> 2);
        return 4;
    }
    }
}

// From src/ThirdParty_Scaleform/0x0095E110_FUN_0095E110.cpp
// FUNCTION: 0x0095E110
template <> void GFxCompactedFont<GPodVector<UByte> >::GlyphReader::NextContour()
{
    if (contours)
    {
        pos += PathDecoder.ReadSInt15(pos, &x);
        pos += PathDecoder.ReadSInt15(pos, &y);

        pos += PathDecoder.ReadUInt30(pos, &edges);
        edgePos = pos;
        inlineEdges = true;
        if (edges & 1)
        {
            edgePos = edges >> 1;
            edgePos += PathDecoder.ReadUInt30(edgePos, &edges);
            inlineEdges = false;
        }
        edges >>= 1;
    }
}

// FUNCTION: 0x0095E1D0
template <class ContainerType> UInt GFxPathDataDecoder<ContainerType>::ReadUInt15(UInt pos, UInt *value) const
{
    UInt first = Data->valueAt(pos);
    if (!(first & 1))
    {
        *value = first >> 1;
        return 1;
    }
    UInt second = Data->valueAt(pos + 1);
    *value = (second << 7) | (first >> 1);
    return 2;
}

// FUNCTION: 0x0095E230
template <class ContainerType> UInt GFxPathDataDecoder<ContainerType>::ReadRawEdge(UInt pos, UByte *out) const
{
    UByte *begin = out;
    *begin++ = Data->valueAt(pos);
    UInt count = g_gfxEdgeTypeBits[begin[-1] & 15];
    UInt remaining = count;
    ++pos;
    ++out;
    while (remaining > 0)
    {
        *out++ = Data->valueAt(pos++);
        --remaining;
    }
    return count + 1;
}

// FUNCTION: 0x0095E2B0
template <> UInt GFxPathDataDecoder<GPodVector<UByte> >::ReadRawEdge(UInt pos, UByte *out) const
{
    unsigned char *begin = out;
    *begin++ = (*Data)[pos];
    unsigned count = g_gfxEdgeTypeBits[begin[-1] & 15];
    ++pos;
    ++out;
    for (unsigned i = 0; i < count; ++i)
    {
        *out++ = (*Data)[pos++];
    }
    return count + 1;
}

// FUNCTION: 0x0095E300
ResourceHandle &ResourceHandle::operator=(const ResourceHandle &other)
{
    target = other.target;
    if (*reinterpret_cast<const int *>(&other.weak) == 0 && reinterpret_cast<GFxResource *const *>(&other)[2] != 0)
        ((GFxResource *)reinterpret_cast<GFxResource *const *>(&other)[2])->AddRef();
    if (*reinterpret_cast<const int *>(&weak) == 0 && reinterpret_cast<GFxResource **>(this)[2] != 0)
        reinterpret_cast<GFxResource **>(this)[2]->Release();
    *reinterpret_cast<int *>(&weak) = *reinterpret_cast<const int *>(&other.weak);
    reinterpret_cast<GFxResource **>(this)[2] = reinterpret_cast<GFxResource *const *>(&other)[2];
    return *this;
}

// FUNCTION: 0x0095E350 GFxFont::GetCharRanges

static GFxString GFx_FormatCharRanges(const GTL::garray<GFxCharRange> &ranges);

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

// FUNCTION: 0x0095E3A0
GFxShapeBase *GFxFontData::GetGlyphShape(UInt indexArg, UInt)
{
    if (indexArg < Glyphs.size())
    {
        GFxShapeBase *shapeVar = Glyphs[indexArg];
        if (shapeVar)
            shapeVar->AddRef();
        return shapeVar;
    }
    else
    {
        return NULL;
    }
}

// FUNCTION: 0x0095E3D0
Float GFxFontData::GetAdvance(UInt glyphIndexArg) const
{

    if (glyphIndexArg == (UInt)-1)
        return GetDefaultGlyphWidth();

    if (AdvanceTable.size() == 0)
    {

        static bool Logged = false;
        if (Logged == false)
        {
            Logged = true;
            GFC_DEBUG_ERROR1(1, "Empty advance table in font %s", GetName());
        }

        return GetDefaultGlyphWidth();
    }

    if (glyphIndexArg < AdvanceTable.size())
    {
        GASSERT(glyphIndexArg != (UInt)-1);
        return AdvanceTable[glyphIndexArg].Advance;
    }
    else
    {

        GASSERT(0);
        return 0;
    }
}

// FUNCTION: 0x0095E410
Float GFxFontData::GetGlyphWidth(UInt glyphIndexArg) const
{
    if (glyphIndexArg == (UInt)-1)
        return GetDefaultGlyphWidth();

    if (glyphIndexArg < AdvanceTable.size())
    {
        GASSERT(glyphIndexArg != (UInt)-1);
        Float wVar = Float(AdvanceTable[glyphIndexArg].Width) / 20.f;
        if (wVar != 0)
            return wVar;
    }
    return GetAdvance(glyphIndexArg);
}

// FUNCTION: 0x0095E470
Float GFxFontData::GetGlyphHeight(UInt glyphIndexArg) const
{

    if (glyphIndexArg == (UInt)-1 || AdvanceTable.size() == 0)
        return GetDefaultGlyphHeight();

    if (glyphIndexArg < AdvanceTable.size())
    {
        GASSERT(glyphIndexArg != (UInt)-1);
        return Float(AdvanceTable[glyphIndexArg].Height) / 20.f;
    }
    else
    {

        GASSERT(AdvanceTable.size() == 0);
        return 0;
    }
}

// FUNCTION: 0x0095E4C0
GRectF &GFxFontData::GetGlyphBounds(UInt glyphIndexArg, GRectF *rectArg) const
{
    if (glyphIndexArg == (UInt)-1)
    {
        rectArg->Left = rectArg->Top = 0;
        rectArg->SetWidth(GetGlyphWidth(glyphIndexArg));
        rectArg->SetHeight(GetGlyphHeight(glyphIndexArg));
    }
    else if (glyphIndexArg < AdvanceTable.size())
    {
        GASSERT(glyphIndexArg != (UInt)-1);
        const AdvanceEntry &eVar = AdvanceTable[glyphIndexArg];
        Float wVar = Float(eVar.Width) / 20.f;
        if (wVar == 0)
            wVar = eVar.Advance;
        Float hVar = Float(eVar.Height) / 20.f;
        rectArg->Left = Float(eVar.Left) / 20.f;
        rectArg->Top = Float(eVar.Top) / 20.f;
        rectArg->SetWidth(wVar);
        rectArg->SetHeight(hVar);
    }
    else
    {

        GFC_DEBUG_ERROR3((AdvanceTable.size() != 0), "Glyph index %d exceeds advance table (size = %d), font = %s",
                         glyphIndexArg, (int)AdvanceTable.size(), GetName());

        rectArg->Left = rectArg->Top = 0;
        rectArg->SetWidth(0);
        rectArg->SetHeight(0);

        if (glyphIndexArg < Glyphs.size())
        {
            GFxShapeBase *sVar = Glyphs[glyphIndexArg];
            if (sVar)
            {
                GRectF boundsVar;
                sVar->ComputeBound(&boundsVar);
                if (boundsVar.IsNormal())
                {
                    Float leftVar = boundsVar.Left;
                    Float topVar = boundsVar.Top;
                    Float wVar = boundsVar.Width();
                    Float hVar = boundsVar.Height();
                    rectArg->Left = leftVar;
                    rectArg->Top = topVar;
                    rectArg->SetWidth(wVar);
                    rectArg->SetHeight(hVar);
                }
            }
        }
    }
    return *rectArg;
}

// From src/ThirdParty_Scaleform/0x0095E650_GFx_FormatCharRanges.cpp
// FUNCTION: 0x0095E650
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

// FUNCTION: 0x0095E7C0
bool GFxFontDataCompactedGfx::HasVectorOrRasterGlyphs() const
{
    return CompactedFont.NumGlyphs != 0;
}

// Top of a glyph's bounds, negated: 0 when the font has no glyph for the code.
// FUNCTION: 0x0095E7D0
UInt16 GFxFontResource::calcTopBound(UInt16 codeArg)
{
    int idxVar = pFont->GetGlyphIndex(codeArg);
    if (idxVar != -1)
    {
        GRectF boundsVar;
        pFont->GetGlyphBounds(idxVar, &boundsVar);
        return UInt16(-boundsVar.Top);
    }
    return 0;
}

// FUNCTION: 0x0095E830 GFxFontResource::calcLowerUpperTop

void GFxFontResource::calcLowerUpperTop(GFxLog *logArg)
{
    SInt16 lowerCaseTopVar = 0;
    SInt16 upperCaseTopVar = 0;
    if (pFont && LowerCaseTop == 0 && UpperCaseTop == 0)
    {
        const UByte upperCaseCandidatesVar[] = "HEFTUVWXZ";
        const UByte lowerCaseCandidatesVar[] = "zxvwy";

        const UByte *pVar;
        for (pVar = upperCaseCandidatesVar; *pVar; ++pVar)
        {
            upperCaseTopVar = calcTopBound(*pVar);
            if (upperCaseTopVar)
                break;
        }

        if (upperCaseTopVar)
        {
            for (pVar = lowerCaseCandidatesVar; *pVar; ++pVar)
            {
                lowerCaseTopVar = calcTopBound(*pVar);
                if (lowerCaseTopVar)
                    break;
            }
        }
    }
    if (lowerCaseTopVar && upperCaseTopVar)
    {
        LowerCaseTop = lowerCaseTopVar;
        UpperCaseTop = upperCaseTopVar;
    }
    else
    {
        if (logArg)
            logArg->LogWarning("Warning: Font '%s%s%s': No hinting chars "
                               "(any of 'HEFTUVWXZ' and 'zxvwy'). Auto-Hinting is disabled\n",
                               GetName(), IsBold() ? " Bold" : "", IsItalic() ? " Italic" : "");
        LowerCaseTop = -1;
        UpperCaseTop = -1;
    }
}

// FUNCTION: 0x0095E960
GFxFontResource::~GFxFontResource()
{
    if (HandlerArrayFlag)
    {
        for (UInt iVar = 0; iVar < pHandlerArray->size(); iVar++)
            (*pHandlerArray)[iVar]->OnDispose(this);
    }
    else if (pHandler)
    {
        pHandler->OnDispose(this);
    }
}

// FUNCTION: 0x0095E9F0 GFxFontResource::GetResourceTypeCode

// FUNCTION: 0x0095EA00 GFxFontResource::GetKey

// FUNCTION: 0x0095EA30
GFxSystemFontResourceKey::GFxSystemFontResourceKey(const char *nameArg, UInt fontFlagsArg,
                                                   GFxFontProvider *fontProviderArg)
{
    SetRefCountMode(GFC_REFCOUNT_THREADSAFE);
    FontName = GFxString(nameArg).ToLower();
    CreateFontFlags = fontFlagsArg & GFxFont::FF_Style_Mask;
    pFontProvider = fontProviderArg;
}

// FUNCTION: 0x0095EAF0
bool GFxSystemFontResourceKey::operator==(GFxSystemFontResourceKey &otherArg) const
{
    return (FontName == otherArg.FontName && pFontProvider == otherArg.pFontProvider &&
            CreateFontFlags == otherArg.CreateFontFlags);
}

// FUNCTION: 0x0095EB50
void GFxSystemFontResourceKeyInterface::Release(KeyHandle hdataArg)
{
    ((GFxSystemFontResourceKey *)hdataArg)->Release();
}

// From src/ThirdParty_Scaleform/0x0095EB70_FUN_0095EB70.cpp
// FUNCTION: 0x0095EB70
inline size_t GFxSystemFontResourceKeyInterface::GetHashCode(GFxResourceKey::KeyHandle hdata) const
{
    unsigned param_1 = (unsigned)hdata;
    unsigned mask = **(unsigned **)(param_1 + 0x14) & 0x7fffffff;
    unsigned *p = *(unsigned **)(param_1 + 0x14);
    unsigned *q = p + 3;
    unsigned value = GFxString::BernsteinHashFunctionCIS(q, mask, 0x1505);
    unsigned x = *(unsigned *)(param_1 + 0x10);
    return (x >> 7) ^ *(unsigned *)(param_1 + 0x18) ^ x ^ value;
}

// From src/ThirdParty_Scaleform/0x0095EBB0_FUN_0095EBB0.cpp
// FUNCTION: 0x0095EBB0
bool GFxSystemFontResourceKeyInterface::KeyEquals(GFxResourceKey::KeyHandle hdata, const GFxResourceKey &other)
{
    GFxSystemFontResourceKey *param1 = (GFxSystemFontResourceKey *)hdata;
    if (this != other.GetKeyInterface())
        return false;
    return *param1 == *(GFxSystemFontResourceKey *)other.GetKeyData();
}

// FUNCTION: 0x0095EBD0
GFxResourceKey GFxFontResource::CreateFontResourceKey(const char *nameArg, UInt fontFlagsArg,
                                                      GFxFontProvider *fontProviderArg)
{
    GPtr<GFxSystemFontResourceKey> dataVar = *new GFxSystemFontResourceKey(nameArg, fontFlagsArg, fontProviderArg);

    return GFxResourceKey(&g_GFxSystemFontResourceKeyInterface, (GFxResourceKey::KeyHandle)dataVar.GetPtr());
}

// Binary search of the glyph table (8-byte records sorted by character code).
// FUNCTION: 0x0095EC40
template <> SInt GFxCompactedFont<GPodBVector<UByte, 12> >::GetGlyphIndex(UInt16 code) const
{
    SInt high = NumGlyphs - 1;
    SInt low = 0;
    if (high >= 0)
    {
        UInt table = GlyphTableOffset;
        do
        {
            SInt mid = (high + low) / 2;
            UInt pos = table + mid * 8;
            UInt value = ((*Decoder.Data)[pos + 1] << 8) | (*Decoder.Data)[pos];
            if (code == value)
                return mid;
            if (code < value)
                high = mid - 1;
            else
                low = mid + 1;
        } while (low <= high);
    }
    return -1;
}

// FUNCTION: 0x0095ECE0
template <> Float GFxCompactedFont<GPodBVector<UByte, 12> >::GetAdvance(UInt glyphIndex) const
{
    UInt pos = GlyphTableOffset + glyphIndex * 8 + 2;
    UInt next = pos + 1;
    const GPodBVector<UByte, 12> &bytes = *Decoder.Data;
    UInt high = bytes.valueAt(next);
    UInt low = bytes.valueAt(pos);
    return Float(UInt(SInt16((high << 8) | low)));
}

// FUNCTION: 0x0095ED40
template <> Float GFxCompactedFont<GPodBVector<UByte, 12> >::GetKerningAdjustment(UInt lastCode, UInt thisCode) const
{
    int end = (int)NumKerningPairs - 1;
    int beg = 0;
    while (beg <= end)
    {
        int mid = (end + beg) / 2;
        UInt pos = KerningTablePos + mid * (2 + 2 + 2);
        UInt char1 = Decoder.ReadUInt16fixlen(pos);
        UInt char2 = Decoder.ReadUInt16fixlen(pos + 2);
        if (char1 == lastCode && char2 == thisCode)
        {
            return Float(Decoder.ReadSInt16fixlen(pos + 4));
        }
        else
        {
            bool pairLess = (lastCode != char1) ? (lastCode < char1) : (thisCode < char2);
            if (pairLess)
                end = mid - 1;
            else
                beg = mid + 1;
        }
    }
    return 0;
}

// FUNCTION: 0x0095EE90
template <> SInt GFxCompactedFont<GPodVector<UByte> >::GetGlyphIndex(UInt16 code) const
{
    SInt high = NumGlyphs - 1;
    SInt low = 0;
    if (high >= 0)
    {
        UInt table = GlyphTableOffset;
        do
        {
            SInt mid = (high + low) / 2;
            UInt pos = table + mid * 8;
            UInt value = ((*Decoder.Data)[pos + 1] << 8) | (*Decoder.Data)[pos];
            if (code == value)
                return mid;
            if (code < value)
                high = mid - 1;
            else
                low = mid + 1;
        } while (low <= high);
    }
    return -1;
}

// Binary search of the sorted 6-byte kerning records (char1, char2, adjustment)
// of a compacted font.
// FUNCTION: 0x0095EEF0
template <class ContainerType>
Float GFxCompactedFont<ContainerType>::GetKerningAdjustment(UInt lastCode, UInt thisCode) const
{
    int end = (int)NumKerningPairs - 1;
    int beg = 0;
    while (beg <= end)
    {
        int mid = (end + beg) / 2;
        UInt pos = KerningTablePos + mid * (2 + 2 + 2);
        UInt char1 = Decoder.ReadUInt16fixlen(pos);
        UInt char2 = Decoder.ReadUInt16fixlen(pos + 2);
        if (char1 == lastCode && char2 == thisCode)
        {
            return Float(Decoder.ReadSInt16fixlen(pos + 4));
        }
        else
        {
            bool pairLess = (lastCode != char1) ? (lastCode < char1) : (thisCode < char2);
            if (pairLess)
                end = mid - 1;
            else
                beg = mid + 1;
        }
    }
    return 0;
}

// FUNCTION: 0x0095EFC0 GAlg::QuickSort<std::garray<GFxCharRange>,GFxCharRangeLess>

// FUNCTION: 0x0095F1A0
template <>
inline __declspec(noinline) void GFxCompactedFont<GPodBVector<UByte, 12> >::GlyphReader::ReadBounds(UInt start)
{
    SInt value;
    pos = start;
    start += PathDecoder.ReadSInt15(start, &value);
    pos = start;
    x1 = SInt16(value);
    start += PathDecoder.ReadSInt15(start, &value);
    pos = start;
    y1 = SInt16(value);
    start += PathDecoder.ReadSInt15(start, &value);
    pos = start;
    x2 = SInt16(value);
    start += PathDecoder.ReadSInt15(start, &value);
    pos = start;
    y2 = SInt16(value);
}

// FUNCTION: 0x0095F220
template <> inline __declspec(noinline) void GFxCompactedFont<GPodVector<UByte> >::GlyphReader::ReadBounds(UInt start)
{
    const GPodVector<UByte> &bytes = *PathDecoder.Data;
    pos = start;
    SInt value;
    pos += ReadCompactSInt15(bytes, pos, value);
    x1 = SInt16(value);
    pos += ReadCompactSInt15(bytes, pos, value);
    y1 = SInt16(value);
    pos += ReadCompactSInt15(bytes, pos, value);
    x2 = SInt16(value);
    pos += ReadCompactSInt15(bytes, pos, value);
    y2 = SInt16(value);
}

// FUNCTION: 0x0095F310
template <> void GFxCompactedFont<GPodVector<UByte> >::GlyphReader::GetBounds(GRectF *bounds) const
{
    Float values[4];
    values[0] = Float(x1);
    values[1] = Float(y1);
    values[2] = Float(x2);
    values[3] = Float(y2);
    bounds->Left = values[0];
    bounds->Top = values[1];
    bounds->Right = values[2];
    bounds->Bottom = values[3];
}

// FUNCTION: 0x0095F370
template <> void GFxCompactedFont<GPodVector<UByte> >::GlyphReader::ReadGlyph(UInt start)
{
    ReadBounds(start);
    pos += PathDecoder.ReadUInt15(pos, &contours);
    NextContour();
}

// FUNCTION: 0x0095F3D0
template <> UInt GFxPathDataDecoder<GPodBVector<UByte, 12> >::ReadEdge(UInt pos, SInt *out) const
{
    UByte bytes[10];
    UInt length = ReadRawEdge(pos, bytes);
    switch (bytes[0] & 15)
    {
    case 0:
        out[0] = 0;
        out[1] = ((SByte)bytes[1] << 4) | (bytes[0] >> 4);
        break;
    case 1:
        out[0] = 0;
        out[1] = (((SByte)bytes[2] << 8) | bytes[1]) << 4 | (bytes[0] >> 4);
        break;
    case 2:
        out[0] = 1;
        out[1] = ((SByte)bytes[1] << 4) | (bytes[0] >> 4);
        break;
    case 3:
        out[0] = 1;
        out[1] = (((SByte)bytes[2] << 8) | bytes[1]) << 4 | (bytes[0] >> 4);
        break;
    case 4:
        out[0] = 2;
        out[1] = ((SByte)(bytes[1] << 6) | (bytes[0] >> 2)) >> 2;
        out[2] = (SByte)bytes[1] >> 2;
        break;
    case 5:
        out[0] = 2;
        out[1] = ((SByte)(bytes[1] << 2) << 2) | (bytes[0] >> 4);
        out[2] = (bytes[1] >> 6) | ((SByte)bytes[2] << 2);
        break;
    case 6:
        out[0] = 2;
        out[1] = (((SByte)(bytes[2] << 6) << 2) | bytes[1]) << 4 | (bytes[0] >> 4);
        out[2] = (bytes[2] >> 2) | ((SByte)bytes[3] << 6);
        break;
    case 7:
        out[1] = (((SByte)(bytes[2] << 2) << 6) | bytes[1]) << 4 | (bytes[0] >> 4);
        out[0] = 2;
        out[2] = ((((SByte)bytes[4] << 8) | bytes[3]) << 2) | (bytes[2] >> 6);
        break;
    case 8:
        out[1] = ((SByte)(bytes[1] << 7) | (bytes[0] >> 1)) >> 3;
        out[2] = (SByte)(bytes[1] << 2) >> 3;
        out[0] = 3;
        out[3] = ((bytes[1] >> 3) | (SByte)(bytes[2] << 5)) >> 3;
        out[4] = (SByte)bytes[2] >> 3;
        break;
    case 9:
        out[1] = ((SByte)(bytes[1] << 5) | (bytes[0] >> 3)) >> 1;
        out[2] = ((bytes[1] >> 2) | (SByte)(bytes[2] << 6)) >> 1;
        out[0] = 3;
        out[3] = ((bytes[2] >> 1) | (SByte)(bytes[3] << 7)) >> 1;
        out[4] = (SByte)bytes[3] >> 1;
        break;
    case 10:
        out[0] = 3;
        out[1] = ((SByte)(bytes[1] << 3) << 1) | (bytes[0] >> 4);
        out[2] = ((SByte)(bytes[2] << 2) << 1) | (bytes[1] >> 5);
        out[3] = ((SByte)(bytes[3] << 1) << 1) | (bytes[2] >> 6);
        out[4] = (bytes[3] >> 7) | ((SByte)bytes[4] << 1);
        break;
    case 11:
        out[0] = 3;
        out[1] = ((SByte)(bytes[1] << 1) << 3) | (bytes[0] >> 4);
        out[2] = (((SByte)(bytes[3] << 6) << 2) | bytes[2]) << 1 | (bytes[1] >> 7);
        out[3] = ((SByte)(bytes[4] << 3) << 3) | (bytes[3] >> 2);
        out[4] = (bytes[4] >> 5) | ((SByte)bytes[5] << 3);
        break;
    case 12:
        out[0] = 3;
        out[1] = (((SByte)(bytes[2] << 7) << 1) | bytes[1]) << 4 | (bytes[0] >> 4);
        out[2] = ((SByte)(bytes[3] << 2) << 5) | (bytes[2] >> 1);
        out[3] = (((SByte)(bytes[5] << 5) << 3) | bytes[4]) << 2 | (bytes[3] >> 6);
        out[4] = (bytes[5] >> 3) | ((SByte)bytes[6] << 5);
        break;
    case 13:
        out[0] = 3;
        out[1] = (((SByte)(bytes[2] << 5) << 3) | bytes[1]) << 4 | (bytes[0] >> 4);
        out[2] = (((SByte)(bytes[4] << 6) << 2) | bytes[3]) << 5 | (bytes[2] >> 3);
        out[3] = (((SByte)(bytes[6] << 7) << 1) | bytes[5]) << 6 | (bytes[4] >> 2);
        out[4] = (bytes[6] >> 1) | ((SByte)bytes[7] << 7);
        break;
    case 14:
        out[0] = 3;
        out[1] = (((SByte)(bytes[2] << 3) << 5) | bytes[1]) << 4 | (bytes[0] >> 4);
        out[2] = (((SByte)(bytes[4] << 2) << 6) | bytes[3]) << 3 | (bytes[2] >> 5);
        out[3] = (((SByte)(bytes[6] << 1) << 7) | bytes[5]) << 2 | (bytes[4] >> 6);
        out[4] = ((((SByte)bytes[8] << 8) | bytes[7]) << 1) | (bytes[6] >> 7);
        break;
    case 15:
        out[0] = 3;
        out[1] = (((SByte)(bytes[2] << 1) << 7) | bytes[1]) << 4 | (bytes[0] >> 4);
        out[2] = (((((SByte)(bytes[5] << 6) << 2) | bytes[4]) << 8) | bytes[3]) << 1 | (bytes[2] >> 7);
        out[3] = (((SByte)(bytes[7] << 3) << 5) | bytes[6]) << 6 | (bytes[5] >> 2);
        out[4] = ((((SByte)bytes[9] << 8) | bytes[8]) << 3) | (bytes[7] >> 5);
        break;
    }
    return length;
}

// FUNCTION: 0x0095F9A0
template <> UInt GFxPathDataDecoder<GPodVector<UByte> >::ReadEdge(UInt pos, SInt *out) const
{
    UByte bytes[11];
    UInt length = ReadRawEdge(pos, bytes);
    switch (bytes[0] & 15)
    {
    case 0:
        out[0] = 0;
        out[1] = ((SByte)bytes[1] << 4) | (bytes[0] >> 4);
        break;
    case 1:
        out[0] = 0;
        out[1] = (((SByte)bytes[2] << 8) | bytes[1]) << 4 | (bytes[0] >> 4);
        break;
    case 2:
        out[0] = 1;
        out[1] = ((SByte)bytes[1] << 4) | (bytes[0] >> 4);
        break;
    case 3:
        out[0] = 1;
        out[1] = (((SByte)bytes[2] << 8) | bytes[1]) << 4 | (bytes[0] >> 4);
        break;
    case 4:
        out[0] = 2;
        out[1] = ((SByte)(bytes[1] << 6) | (bytes[0] >> 2)) >> 2;
        out[2] = (SByte)bytes[1] >> 2;
        break;
    case 5:
        out[0] = 2;
        out[1] = ((SByte)(bytes[1] << 2) << 2) | (bytes[0] >> 4);
        out[2] = (bytes[1] >> 6) | ((SByte)bytes[2] << 2);
        break;
    case 6:
        out[0] = 2;
        out[1] = (((SByte)(bytes[2] << 6) << 2) | bytes[1]) << 4 | (bytes[0] >> 4);
        out[2] = (bytes[2] >> 2) | ((SByte)bytes[3] << 6);
        break;
    case 7:
        out[1] = (((SByte)(bytes[2] << 2) << 6) | bytes[1]) << 4 | (bytes[0] >> 4);
        out[0] = 2;
        out[2] = (((SByte)bytes[4] << 8) | bytes[3]) << 2 | (bytes[2] >> 6);
        break;
    case 8:
        out[1] = ((SByte)(bytes[1] << 7) | (bytes[0] >> 1)) >> 3;
        out[2] = (SByte)(bytes[1] << 2) >> 3;
        out[0] = 3;
        out[3] = ((bytes[1] >> 3) | (SByte)(bytes[2] << 5)) >> 3;
        static_cast<volatile SInt *>(out)[4] = (SByte)bytes[2] >> 3;
        break;
    case 9:
        out[1] = ((SByte)(bytes[1] << 5) | (bytes[0] >> 3)) >> 1;
        out[2] = ((bytes[1] >> 2) | (SByte)(bytes[2] << 6)) >> 1;
        out[0] = 3;
        out[3] = ((bytes[2] >> 1) | (SByte)(bytes[3] << 7)) >> 1;
        static_cast<volatile SInt *>(out)[4] = (SByte)bytes[3] >> 1;
        break;
    case 10:
        out[1] = ((SByte)(bytes[1] << 3) << 1) | (bytes[0] >> 4);
        out[2] = ((SByte)(bytes[2] << 2) << 1) | (bytes[1] >> 5);
        out[3] = ((SByte)(bytes[3] << 1) << 1) | (bytes[2] >> 6);
        out[0] = 3;
        static_cast<volatile SInt *>(out)[4] = (bytes[3] >> 7) | ((SByte)bytes[4] << 1);
        break;
    case 11:
        out[1] = ((SByte)(bytes[1] << 1) << 3) | (bytes[0] >> 4);
        out[2] = (((SByte)(bytes[3] << 6) << 2) | bytes[2]) << 1 | (bytes[1] >> 7);
        out[3] = ((SByte)(bytes[4] << 3) << 3) | (bytes[3] >> 2);
        out[0] = 3;
        out[4] = (bytes[4] >> 5) | ((SByte)bytes[5] << 3);
        break;
    case 12:
        out[1] = (((SByte)(bytes[2] << 7) << 1) | bytes[1]) << 4 | (bytes[0] >> 4);
        out[2] = ((SByte)(bytes[3] << 2) << 5) | (bytes[2] >> 1);
        out[3] = (((SByte)(bytes[5] << 5) << 3) | bytes[4]) << 2 | (bytes[3] >> 6);
        out[0] = 3;
        static_cast<volatile SInt *>(out)[4] = (bytes[5] >> 3) | ((SByte)bytes[6] << 5);
        break;
    case 13:
        out[1] = (((SByte)(bytes[2] << 5) << 3) | bytes[1]) << 4 | (bytes[0] >> 4);
        out[2] = (((SByte)(bytes[4] << 6) << 2) | bytes[3]) << 5 | (bytes[2] >> 3);
        out[3] = (((SByte)(bytes[6] << 7) << 1) | bytes[5]) << 6 | (bytes[4] >> 2);
        out[0] = 3;
        static_cast<volatile SInt *>(out)[4] = (bytes[6] >> 1) | ((SByte)bytes[7] << 7);
        break;
    case 14:
        out[0] = 3;
        out[1] = (((SByte)(bytes[2] << 3) << 5) | bytes[1]) << 4 | (bytes[0] >> 4);
        out[2] = (((SByte)(bytes[4] << 2) << 6) | bytes[3]) << 3 | (bytes[2] >> 5);
        out[3] = (((SByte)(bytes[6] << 1) << 7) | bytes[5]) << 2 | (bytes[4] >> 6);
        static_cast<volatile SInt *>(out)[4] = ((((SByte)bytes[8] << 8) | bytes[7]) << 1) | (bytes[6] >> 7);
        break;
    case 15:
        out[1] = (((SByte)(bytes[2] << 1) << 7) | bytes[1]) << 4 | (bytes[0] >> 4);
        out[2] = ((((SByte)(bytes[5] << 6) << 2) | bytes[4]) << 8 | bytes[3]) << 1 | (bytes[2] >> 7);
        out[3] = (((SByte)(bytes[7] << 3) << 5) | bytes[6]) << 6 | (bytes[5] >> 2);
        out[0] = 3;
        static_cast<volatile SInt *>(out)[4] = ((((SByte)bytes[9] << 8) | bytes[8]) << 3) | (bytes[7] >> 5);
        break;
    }
    return length;
}

// FUNCTION: 0x0095FF70 GFxTextureGlyph::operator=

// FUNCTION: 0x00960000
const GFxTextureGlyph &GFxTextureGlyphData::GetTextureGlyph(UInt glyphIndexArg) const
{
    if (glyphIndexArg >= TextureGlyphs.size())
    {
        static const GFxTextureGlyph dummyTextureGlyph;
        return dummyTextureGlyph;
    }
    return TextureGlyphs[glyphIndexArg];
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

// FUNCTION: 0x00960150
GFxFontDataCompactedGfx::~GFxFontDataCompactedGfx()
{
}

// FUNCTION: 0x009601B0
int GFxFontDataCompactedGfx::GetGlyphIndex(UInt16 code)
{
    return CompactedFont.GetGlyphIndex(code);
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

// FUNCTION: 0x00960270
GFxFontResource::GFxFontResource(GFxFont *fontArg, GFxResourceBinding *bindingArg) : pBinding(bindingArg)
{
    pFont = fontArg;
    pTGData = fontArg ? fontArg->GetTextureGlyphData() : 0;
    HandlerArrayFlag = 0;
    pHandler = 0;
    LowerCaseTop = 0;
    UpperCaseTop = 0;
}

// FUNCTION: 0x00960310 GFxFontResource::`scalar deleting destructor'

// FUNCTION: 0x00960330
GFxFontResource::GFxFontResource(GFxFont *fontArg, const GFxResourceKey &keyArg) : pBinding(0)
{
    pFont = fontArg;
    pTGData = fontArg ? fontArg->GetTextureGlyphData() : 0;
    HandlerArrayFlag = 0;
    pHandler = 0;
    FontKey = keyArg;
    LowerCaseTop = 0;
    UpperCaseTop = 0;
}

// FUNCTION: 0x00960450
GFxFontResource *GFxFontResource::CreateFontResource(const char *nameArg, UInt fontFlagsArg,
                                                     GFxFontProvider *providerArg, GFxResourceWeakLib *libArg)
{
    GASSERT(nameArg && providerArg && libArg);

    GFxResourceKey fontKeyVar = CreateFontResourceKey(nameArg, fontFlagsArg, providerArg);
    GFxResourceLib::BindHandle bhVar;
    GFxFontResource *fontResVar = 0;

    if (libArg->BindResourceKey(&bhVar, fontKeyVar) == GFxResourceLib::RS_NeedsResolve)
    {

        GPtr<GFxFont> externalFontVar = *providerArg->CreateFont(nameArg, fontFlagsArg);
        if (externalFontVar)
            fontResVar = new GFxFontResource(externalFontVar, fontKeyVar);

        if (fontResVar)
        {
            bhVar.ResolveResource(fontResVar);
        }
        else
        {
            bhVar.CancelResolve("");
        }
    }
    else
    {

        fontResVar = (GFxFontResource *)bhVar.WaitForResolve();
        GASSERT(fontResVar->GetResourceType() == RT_Font);
    }

    return fontResVar;
}

// FUNCTION: 0x00960580 std::garray<GPtr<GFxShapeBase> >::resize_impl

// FUNCTION: 0x00960650 std::garray<GFxFontData::AdvanceEntry>::resize_impl

// FUNCTION: 0x009606C0
template <> Float GFxCompactedFont<GPodBVector<UByte, 12> >::GetGlyphWidth(UInt glyphIndex) const
{
    WidthBounds bounds = ReadWidthBounds(glyphIndex);
    return Float(bounds.right - bounds.left);
}

// FUNCTION: 0x00960770
template <> Float GFxCompactedFont<GPodBVector<UByte, 12> >::GetGlyphHeight(UInt glyphIndex) const
{
    GlyphReader reader(Decoder.Data);
    reader.ReadBounds(Decoder.ReadUInt32fixlen(GlyphTableOffset + glyphIndex * 8 + 4));
    if (reader.x1 >= reader.x2 || reader.y1 >= reader.y2)
        reader.y1 = reader.y2 = 0;
    return Float(SInt(reader.y2) - SInt(reader.y1));
}

// FUNCTION: 0x009607E0
template <> Float GFxCompactedFont<GPodVector<UByte> >::GetGlyphWidth(UInt glyphIndex) const
{
    WidthBounds bounds = ReadContiguousWidthBounds(this, glyphIndex);
    return Float(bounds.right - bounds.left);
}

// FUNCTION: 0x00960880
template <> Float GFxCompactedFont<GPodVector<UByte> >::GetGlyphHeight(UInt glyphIndex) const
{
    GlyphReader reader(Decoder.Data);
    reader.ReadBounds(Decoder.ReadUInt32fixlen(GlyphTableOffset + glyphIndex * 8 + 4));
    if (reader.x1 >= reader.x2 || reader.y1 >= reader.y2)
        reader.y1 = reader.y2 = 0;
    return Float(SInt(reader.y2) - SInt(reader.y1));
}

// FUNCTION: 0x00960910 GFxResourceBinding::operator[]<GFxImageResource>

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

// FUNCTION: 0x00960960
template <> void GFxCompactedFont<GPodBVector<UByte, 12> >::GetGlyphBounds(UInt glyphIndex, GRectF *prect) const
{
    GlyphReader reader(Decoder.Data);
    UInt pos = GlyphTableOffset + glyphIndex * 8;
    UInt start = Decoder.ReadUInt32fixlen(pos + 4);
    reader.ReadBounds(start);
    if (reader.x1 >= reader.x2 || reader.y1 >= reader.y2)
    {
        // An empty glyph: its bounds are the advance (the 16-bit word at +2 of the glyph's table entry).
        UInt low = pos + 2;
        UInt high = low + 1;
        reader.x1 = reader.y1 = reader.y2 = 0;
        reader.x2 = ((*Decoder.Data)[high] << 8) | (*Decoder.Data)[low];
    }
    reader.GetBounds(prect);
}

// From src/ThirdParty_Scaleform/0x00960A10_FUN_00960A10.cpp
// FUNCTION: 0x00960A10
template <> void GFxCompactedFont<GPodBVector<UByte, 12> >::AcquirePath(UInt glyphIndex, GlyphReader *reader) const
{
    UInt start = Decoder.ReadUInt32fixlen(GlyphTableOffset + glyphIndex * 8 + 4);
    reader->ReadBounds(start);
    reader->pos += reader->PathDecoder.ReadUInt15(reader->pos, &reader->contours);
    reader->NextContour();
}

// The paged container's edge decoder: the same accumulation as the contiguous one's.
// FUNCTION: 0x00960A50
template <> void GFxCompactedFont<GPodBVector<UByte, 12> >::GlyphReader::ReadEdge(SInt *edge)
{
    edgePos += PathDecoder.ReadEdge(edgePos, edge);
    switch (edge[0])
    {
    case 0:
        x += edge[1];
        edge[0] = 2;
        edge[1] = x;
        edge[2] = y;
        break;
    case 1:
        y += edge[1];
        edge[0] = 2;
        edge[1] = x;
        edge[2] = y;
        break;
    case 2:
        x += edge[1];
        y += edge[2];
        edge[1] = x;
        edge[2] = y;
        break;
    case 3:
        x += edge[1];
        y += edge[2];
        edge[1] = x;
        edge[2] = y;
        x += edge[3];
        y += edge[4];
        edge[3] = x;
        edge[4] = y;
        break;
    }
    if (edges)
        --edges;
    if (!edges && inlineEdges)
        pos = edgePos;
}

// FUNCTION: 0x00960B20
template <> void GFxCompactedFont<GPodVector<UByte> >::GetGlyphBounds(UInt glyphIndex, GRectF *prect) const
{
    GlyphReader reader(Decoder.Data);
    UInt pos = GlyphTableOffset + glyphIndex * 8;
    UInt start = Decoder.ReadUInt32fixlen(pos + 4);
    reader.ReadBounds(start);
    if (reader.x1 >= reader.x2 || reader.y1 >= reader.y2)
    {
        UInt low = pos + 2;
        UInt high = low + 1;
        reader.x1 = reader.y1 = reader.y2 = 0;
        reader.x2 = ((*Decoder.Data)[high] << 8) | (*Decoder.Data)[low];
    }
    reader.GetBounds(prect);
}

// The glyph table's second word is the glyph's offset.
// FUNCTION: 0x00960BD0
template <> void GFxCompactedFont<GPodVector<UByte> >::AcquirePath(UInt glyphIndex, GlyphReader *reader) const
{
    reader->ReadGlyph(Decoder.ReadUInt32fixlen(GlyphTableOffset + glyphIndex * 8 + 4));
}

// Decodes the next edge of the current contour into absolute coordinates:
// horizontal (0) and vertical (1) lines become lines (2); a quadratic curve (3)
// carries its control point then its anchor.
// FUNCTION: 0x00960C10
template <> void GFxCompactedFont<GPodVector<UByte> >::GlyphReader::ReadEdge(SInt *edge)
{
    edgePos += PathDecoder.ReadEdge(edgePos, edge);
    switch (edge[0])
    {
    case 0:
        x += edge[1];
        edge[0] = 2;
        edge[1] = x;
        edge[2] = y;
        break;
    case 1:
        y += edge[1];
        edge[0] = 2;
        edge[1] = x;
        edge[2] = y;
        break;
    case 2:
        x += edge[1];
        y += edge[2];
        edge[1] = x;
        edge[2] = y;
        break;
    case 3:
        x += edge[1];
        y += edge[2];
        edge[1] = x;
        edge[2] = y;
        x += edge[3];
        y += edge[4];
        edge[3] = x;
        edge[4] = y;
        break;
    }
    if (edges)
        --edges;
    if (!edges && inlineEdges)
        pos = edgePos;
}

// FUNCTION: 0x00960CE0 std::ghash_set::set_raw_capacity

// FUNCTION: 0x00960E10 std::ghash_set<std::ghash_node<unsigned short,unsigned short,std::gidentity_hash<unsigned short> >,std::ghash_node<unsigned short,unsigned short,std::gidentity_hash<unsigned short> >::node_hashf,std::ghash_node<unsigned short,unsigned short,std::gidentity_hash<unsigned short> >::node_althashf,std::ghashset_entry<std::ghash_node<unsigned short,unsigned short,std::gidentity_hash<unsigned short> >,std::ghash_node<unsigned short,unsigned short,std::gidentity_hash<unsigned short> >::node_hashf> >::find_index_core<unsigned short>

// FUNCTION: 0x00960E70
GImageInfoBase *GFxTextureGlyph::GetImageInfo(const GFxResourceBinding *bindingArg) const
{
    GFxImageResource *imageResVar = (*bindingArg)[pImage];
    return imageResVar ? imageResVar->GetImageInfo() : 0;
}

// FUNCTION: 0x00960ED0
GFxFontDataCompactedSwf::GFxFontDataCompactedSwf() : Container(256), CompactedFont(Container), GlyphCount(0)
{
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

// FUNCTION: 0x00961010
GFxFontDataCompactedGfx::GFxFontDataCompactedGfx() : CompactedFont(Container)
{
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

// FUNCTION: 0x00961140 std::ghash_set<std::ghash_node<unsigned short,unsigned short,std::gidentity_hash<unsigned short> >,std::ghash_node<unsigned short,unsigned short,std::gidentity_hash<unsigned short> >::node_hashf,std::ghash_node<unsigned short,unsigned short,std::gidentity_hash<unsigned short> >::node_althashf,std::ghashset_entry<std::ghash_node<unsigned short,unsigned short,std::gidentity_hash<unsigned short> >,std::ghash_node<unsigned short,unsigned short,std::gidentity_hash<unsigned short> >::node_hashf> >::begin

// From src/ThirdParty_Scaleform/0x00961180_FUN_00961180.cpp
// FUNCTION: 0x00961180
template <> UInt GFxCompactedFont<GPodBVector<UByte, 12> >::AcquireFont(UInt startPos)
{
    if (Decoder.Data->size() < startPos + 15)
        return 0;

    UInt nameLen = 0;
    while ((*Decoder.Data)[startPos + nameLen])
        ++nameLen;
    Name.allocate(nameLen + 1);
    for (UInt i = 0; i < Name.size(); ++i)
        Name[i] = (*Decoder.Data)[startPos + i];

    UInt pos = startPos + Name.size();
    Flags = Decoder.ReadUInt16fixlen(pos);
    pos += 2;
    NominalSize = Decoder.ReadUInt16fixlen(pos);
    pos += 2;
    Ascent = Float(Decoder.ReadSInt16fixlen(pos));
    pos += 2;
    Descent = Float(Decoder.ReadSInt16fixlen(pos));
    pos += 2;
    Leading = Float(Decoder.ReadSInt16fixlen(pos));
    pos += 2;
    UInt count = Decoder.ReadUInt32fixlen(pos);
    NumGlyphs = count;
    pos += 4;
    pos += Decoder.ReadUInt32fixlen(pos) + 4;
    GlyphTableOffset = pos;
    pos += count * 8;
    pos += Decoder.ReadUInt30(pos, &NumKerningPairs);
    KerningTablePos = pos;
    return pos + NumKerningPairs * 6 - startPos;
}

// FUNCTION: 0x00961670 std::ghashset_entry<std::ghash_node<GFxResourceId,GFxResourcePtr<GFxImageResource>,std::gfixed_size_hash<GFxResourceId> >,std::ghash_node<GFxResourceId,GFxResourcePtr<GFxImageResource>,std::gfixed_size_hash<GFxResourceId> >::node_hashf>::get_cached_hash

// FUNCTION: 0x009616A0 std::ghash_set::set_raw_capacity

// FUNCTION: 0x009617F0 std::ghash_set<std::ghash_node<GFxFontData::KerningPair,float,std::gfixed_size_hash<GFxFontData::KerningPair> >,std::ghash_node<GFxFontData::KerningPair,float,std::gfixed_size_hash<GFxFontData::KerningPair> >::node_hashf,std::ghash_node<GFxFontData::KerningPair,float,std::gfixed_size_hash<GFxFontData::KerningPair> >::node_althashf,std::ghashset_entry<std::ghash_node<GFxFontData::KerningPair,float,std::gfixed_size_hash<GFxFontData::KerningPair> >,std::ghash_node<GFxFontData::KerningPair,float,std::gfixed_size_hash<GFxFontData::KerningPair> >::node_hashf> >::find_index_core<GFxFontData::KerningPair>

// FUNCTION: 0x009618A0 std::ghash_set<std::ghash_node<unsigned short,unsigned short,std::gidentity_hash<unsigned short> >,std::ghash_node<unsigned short,unsigned short,std::gidentity_hash<unsigned short> >::node_hashf,std::ghash_node<unsigned short,unsigned short,std::gidentity_hash<unsigned short> >::node_althashf,std::ghashset_entry<std::ghash_node<unsigned short,unsigned short,std::gidentity_hash<unsigned short> >,std::ghash_node<unsigned short,unsigned short,std::gidentity_hash<unsigned short> >::node_hashf> >::add<std::ghash_node<unsigned short,unsigned short,std::gidentity_hash<unsigned short> > >

// FUNCTION: 0x009619B0
void GFxTextureGlyphData::AddTextureGlyph(UInt glyphIndexArg, const GFxTextureGlyph &glyphArg)
{
    GASSERT(glyphIndexArg != (UInt)-1);

    if (TextureGlyphs.size() <= glyphIndexArg)
    {
        TextureGlyphs.resize(glyphIndexArg + 1);
        if (TextureGlyphs.size() <= glyphIndexArg)
            return;
    }

    GASSERT(glyphArg.HasImageResource());
    GASSERT(TextureGlyphs[glyphIndexArg].HasImageResource() == false);
    TextureGlyphs[glyphIndexArg] = glyphArg;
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

GFxTextureGlyphData *GFxFontDataCompactedGfx::GetTextureGlyphData() const
{
    return pTGData;
}

void GFxFontDataCompactedGfx::SetTextureGlyphData(GFxTextureGlyphData *ptextureGlyphData)
{
    pTGData = ptextureGlyphData;
}

UInt GFxFontDataCompactedGfx::GetGlyphShapeCount() const
{
    return CompactedFont.NumGlyphs;
}

const char *GFxFontDataCompactedGfx::GetName() const
{
    return CompactedFont.GetName();
}

void GFxTextureGlyphData::WipeTextureGlyphs()
{

    GFxTextureGlyph defaultTgVar;
    for (UPInt iVar = 0, nVar = TextureGlyphs.size(); iVar < nVar; iVar++)
        TextureGlyphs[iVar] = defaultTgVar;
}

void GFxTextureGlyphData::VisitTextureGlyphs(TextureGlyphVisitor *visitorArg)
{
    GASSERT(visitorArg);

    for (UPInt iVar = 0, nVar = TextureGlyphs.size(); iVar < nVar; ++iVar)
        visitorArg->Visit((UInt)iVar, &TextureGlyphs[iVar]);
}

void GFxTextureGlyphData::VisitTextures(TexturesVisitor *visitorArg, GFxResourceBinding *bindingArg)
{
    GASSERT(visitorArg);

    ImageResourceHash::const_iterator iterVar = GlyphsTextures.begin();
    for (; iterVar != GlyphsTextures.end(); ++iterVar)
    {
        GFxResource *resVar = (*bindingArg)[iterVar->second];
        GASSERT(resVar->GetResourceType() == GFxResource::RT_Image);
        visitorArg->Visit(iterVar->first, (GFxImageResource *)resVar);
    }
}

bool GFxFont::IsCJK(UInt16 codeArg)
{
    static const UInt16 ranges[] = {0x1100, 0x11FF,

                                    0x2E80, 0x2FDF,

                                    0x2FF0, 0x4DB5,

                                    0x4DC0, 0x9FBB,

                                    0xAC00, 0xD7A3,

                                    0xF900, 0xFAFF,

                                    0xFF62, 0xFFDC,

                                    0,      0};
    for (UInt iVar = 0; ranges[iVar]; iVar += 2)
    {
        if (codeArg >= ranges[iVar] && codeArg <= ranges[iVar + 1])
            return true;
    }
    return false;
}

template UInt GFxPathDataDecoder<GPodBVector<UByte, 12> >::ReadUInt32fixlen(UInt) const;

template UInt GFxPathDataDecoder<GPodBVector<UByte, 12> >::ReadSInt15(UInt, SInt *) const;

template UInt GFxPathDataDecoder<GPodBVector<UByte, 12> >::ReadUInt30(UInt pos, UInt *v) const;

template UInt GFxPathDataDecoder<GPodBVector<UByte, 12> >::ReadUInt15(UInt, UInt *) const;

template UInt GFxPathDataDecoder<GPodBVector<UByte, 12> >::ReadRawEdge(UInt, UByte *) const;

template Float GFxCompactedFont<GPodVector<UByte> >::GetKerningAdjustment(UInt lastCode, UInt thisCode) const;

// FUNCTION: 0x009619F0
GRectF &GFxFontDataCompactedSwf::GetGlyphBounds(UInt glyphIndex, GRectF *prect) const
{
    return *ScaleGlyphBounds(this, glyphIndex, prect);
}

// Reads the DefineCompactedFont payload and copies its metrics into the font.
// FUNCTION: 0x00961A10
void GFxFontDataCompactedGfx::Read(GFxLoadProcess *load, const GFxTagInfo &tag)
{
    GFxStream *in = load->GetStream();
    in->LogParse("reading DefineCompactedFont:\n");

    UInt dataSize = tag.TagLength - 2;
    UByte *buf = (UByte *)GALLOC(GFx_CompactedFontBufSize);
    GFx_ReadCompactedFontData(Container, in, dataSize, buf);

    CompactedFont.AcquireFont(0);
    SetFontMetrics(CompactedFont.GetLeading(), CompactedFont.GetAscent(), CompactedFont.GetDescent());
    in->LogParse("read font \"%s\"\n", GetName());
    Flags = CompactedFont.GetFontFlags();
    if (buf)
        GFREE(buf);
}

// FUNCTION: 0x009613D0
template <> UInt GFxCompactedFont<GPodVector<UByte> >::AcquireFont(UInt startPos)
{
    if (Decoder.Data->size() < startPos + 15)
        return 0;

    UInt nameLen = 0;
    while ((*Decoder.Data)[startPos + nameLen])
        ++nameLen;
    Name.allocate(nameLen + 1);
    for (UInt i = 0; i < Name.size(); ++i)
        Name[i] = (*Decoder.Data)[startPos + i];

    UInt pos = startPos + Name.size();
    Flags = Decoder.ReadUInt16fixlen(pos);
    pos += 2;
    NominalSize = Decoder.ReadUInt16fixlen(pos);
    pos += 2;
    Ascent = Float(Decoder.ReadSInt16fixlen(pos));
    pos += 2;
    Descent = Float(Decoder.ReadSInt16fixlen(pos));
    pos += 2;
    Leading = Float(Decoder.ReadSInt16fixlen(pos));
    pos += 2;
    NumGlyphs = Decoder.ReadUInt32fixlen(pos);
    pos += 4;
    pos += Decoder.ReadUInt32fixlen(pos) + 4;
    GlyphTableOffset = pos;
    pos += NumGlyphs * 8;
    pos += Decoder.ReadUInt30(pos, &NumKerningPairs);
    KerningTablePos = pos;
    return pos + NumKerningPairs * 6 - startPos;
}

// FUNCTION: 0x00961B70
GRectF &GFxFontDataCompactedGfx::GetGlyphBounds(UInt glyphIndex, GRectF *prect) const
{
    return *ScaleGlyphBounds(this, glyphIndex, prect);
}

// FUNCTION: 0x00961B90 std::ghash_set<std::ghash_node<GFxResourceId,GFxResourcePtr<GFxImageResource>,std::gfixed_size_hash<GFxResourceId> >,std::ghash_node<GFxResourceId,GFxResourcePtr<GFxImageResource>,std::gfixed_size_hash<GFxResourceId> >::node_hashf,std::ghash_node<GFxResourceId,GFxResourcePtr<GFxImageResource>,std::gfixed_size_hash<GFxResourceId> >::node_althashf,std::ghashset_entry<std::ghash_node<GFxResourceId,GFxResourcePtr<GFxImageResource>,std::gfixed_size_hash<GFxResourceId> >,std::ghash_node<GFxResourceId,GFxResourcePtr<GFxImageResource>,std::gfixed_size_hash<GFxResourceId> >::node_hashf> >::find_index_core<std::ghash_node<GFxResourceId,GFxResourcePtr<GFxImageResource>,std::gfixed_size_hash<GFxResourceId> >::node_ref>

// FUNCTION: 0x00961C40 std::ghash_set<std::ghash_node<unsigned short,unsigned short,std::gidentity_hash<unsigned short> >,std::ghash_node<unsigned short,unsigned short,std::gidentity_hash<unsigned short> >::node_hashf,std::ghash_node<unsigned short,unsigned short,std::gidentity_hash<unsigned short> >::node_althashf,std::ghashset_entry<std::ghash_node<unsigned short,unsigned short,std::gidentity_hash<unsigned short> >,std::ghash_node<unsigned short,unsigned short,std::gidentity_hash<unsigned short> >::node_hashf> >::add<std::ghash_node<unsigned short,unsigned short,std::gidentity_hash<unsigned short> >::node_ref>

// FUNCTION: 0x00961D70 std::ghash_set<std::ghash_node<GFxFontData::KerningPair,float,std::gfixed_size_hash<GFxFontData::KerningPair> >,std::ghash_node<GFxFontData::KerningPair,float,std::gfixed_size_hash<GFxFontData::KerningPair> >::node_hashf,std::ghash_node<GFxFontData::KerningPair,float,std::gfixed_size_hash<GFxFontData::KerningPair> >::node_althashf,std::ghashset_entry<std::ghash_node<GFxFontData::KerningPair,float,std::gfixed_size_hash<GFxFontData::KerningPair> >,std::ghash_node<GFxFontData::KerningPair,float,std::gfixed_size_hash<GFxFontData::KerningPair> >::node_hashf> >::find_index_alt<GFxFontData::KerningPair>

// FUNCTION: 0x00961DC0 std::ghash_set<std::ghash_node<GFxResourceId,GFxResourcePtr<GFxImageResource>,std::gfixed_size_hash<GFxResourceId> >,std::ghash_node<GFxResourceId,GFxResourcePtr<GFxImageResource>,std::gfixed_size_hash<GFxResourceId> >::node_hashf,std::ghash_node<GFxResourceId,GFxResourcePtr<GFxImageResource>,std::gfixed_size_hash<GFxResourceId> >::node_althashf,std::ghashset_entry<std::ghash_node<GFxResourceId,GFxResourcePtr<GFxImageResource>,std::gfixed_size_hash<GFxResourceId> >,std::ghash_node<GFxResourceId,GFxResourcePtr<GFxImageResource>,std::gfixed_size_hash<GFxResourceId> >::node_hashf> >::set_raw_capacity

// FUNCTION: 0x00961F30 std::ghash_set<std::ghash_node<GFxFontData::KerningPair,float,std::gfixed_size_hash<GFxFontData::KerningPair> >,std::ghash_node<GFxFontData::KerningPair,float,std::gfixed_size_hash<GFxFontData::KerningPair> >::node_hashf,std::ghash_node<GFxFontData::KerningPair,float,std::gfixed_size_hash<GFxFontData::KerningPair> >::node_althashf,std::ghashset_entry<std::ghash_node<GFxFontData::KerningPair,float,std::gfixed_size_hash<GFxFontData::KerningPair> >,std::ghash_node<GFxFontData::KerningPair,float,std::gfixed_size_hash<GFxFontData::KerningPair> >::node_hashf> >::add<std::ghash_node<GFxFontData::KerningPair,float,std::gfixed_size_hash<GFxFontData::KerningPair> > >

// FUNCTION: 0x00962080 GFx_GetCompactedFontCharRanges<GFxFontDataCompactedSwf>

// FUNCTION: 0x00962250 GFx_GetCompactedFontCharRanges<GFxFontDataCompactedGfx>

// FUNCTION: 0x00962380 std::ghash_set<std::ghash_node<GFxFontData::KerningPair,float,std::gfixed_size_hash<GFxFontData::KerningPair> > >::add<std::ghash_node<GFxFontData::KerningPair,float,std::gfixed_size_hash<GFxFontData::KerningPair> >::node_ref>

// FUNCTION: 0x009624F0 std::ghash_set<GFxResourceId,GFxResourcePtr<GFxImageResource>>::add

// FUNCTION: 0x00962660
GFxFontData::GFxFontData() : GFxFont(), Name(NULL)
{
}

// FUNCTION: 0x009626C0 GFxFontData::SetTextureGlyphData

// FUNCTION: 0x009626F0 GFxFontData::HasVectorOrRasterGlyphs

// FUNCTION: 0x00962710
GFxFontData::GFxFontData(const char *nameArg, UInt fontFlagsArg) : GFxFont(fontFlagsArg), Name(NULL)
{
    Name = (char *)GALLOC(gfc_strlen(nameArg) + 1);
    if (Name)
        gfc_strcpy(Name, gfc_strlen(nameArg) + 1, nameArg);

    SetHasLayout(1);
}

// FUNCTION: 0x009627C0
GFxFontData::~GFxFontData()
{
    Glyphs.resize(0);

    if (Name)
    {
        GFREE(Name);
        Name = NULL;
    }
}

// FUNCTION: 0x00962840
int GFxFontData::GetGlyphIndex(UInt16 codeArg)
{
    UInt16 glyphIndexVar;
    if (CodeTable.get(codeArg, &glyphIndexVar))
    {
        return glyphIndexVar;
    }
    return -1;
}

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

// FUNCTION: 0x00963600 std::ghash_set<std::ghash_node<GFxResourceId,GFxResourcePtr<GFxImageResource>,std::gfixed_size_hash<GFxResourceId> >,std::ghash_node<GFxResourceId,GFxResourcePtr<GFxImageResource>,std::gfixed_size_hash<GFxResourceId> >::node_hashf,std::ghash_node<GFxResourceId,GFxResourcePtr<GFxImageResource>,std::gfixed_size_hash<GFxResourceId> >::node_althashf,std::ghashset_entry<std::ghash_node<GFxResourceId,GFxResourcePtr<GFxImageResource>,std::gfixed_size_hash<GFxResourceId> >,std::ghash_node<GFxResourceId,GFxResourcePtr<GFxImageResource>,std::gfixed_size_hash<GFxResourceId> >::node_hashf> >::add<std::ghash_node<GFxResourceId,GFxResourcePtr<GFxImageResource>,std::gfixed_size_hash<GFxResourceId> >::node_ref>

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

// FUNCTION: 0x009638E0
Float GFxFontData::GetKerningAdjustment(UInt lastCodeArg, UInt codeArg) const
{
    Float adjustmentVar;
    KerningPair kVar;
    kVar.Char0 = (UInt16)lastCodeArg;
    kVar.Char1 = (UInt16)codeArg;
    if (KerningPairs.get(kVar, &adjustmentVar))
    {
        return adjustmentVar;
    }
    return 0;
}

// FUNCTION: 0x00963930
void GFxFontResource::AddDisposeHandler(DisposeHandler *handlerArg)
{
    if (pHandler)
    {
        if (!HandlerArrayFlag)
        {
            DisposeHandler *oldHandlerVar = pHandler;
            if ((pHandlerArray = new GTL::garray<DisposeHandler *>) != 0)
            {
                pHandlerArray->push_back(oldHandlerVar);
                HandlerArrayFlag = 1;
            }
            else
                return;
        }
        pHandlerArray->push_back(handlerArg);
        return;
    }

    pHandler = handlerArg;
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

// FUNCTION: 0x00963CF0 std::ghash_set<std::ghash_node<GFxResourceId,GFxResourcePtr<GFxImageResource>,std::gfixed_size_hash<GFxResourceId> >,std::ghash_node<GFxResourceId,GFxResourcePtr<GFxImageResource>,std::gfixed_size_hash<GFxResourceId> >::node_hashf,std::ghash_node<GFxResourceId,GFxResourcePtr<GFxImageResource>,std::gfixed_size_hash<GFxResourceId> >::node_althashf,std::ghashset_entry<std::ghash_node<GFxResourceId,GFxResourcePtr<GFxImageResource>,std::gfixed_size_hash<GFxResourceId> >,std::ghash_node<GFxResourceId,GFxResourcePtr<GFxImageResource>,std::gfixed_size_hash<GFxResourceId> >::node_hashf> >::set<std::ghash_node<GFxResourceId,GFxResourcePtr<GFxImageResource>,std::gfixed_size_hash<GFxResourceId> >::node_ref>

// Reads glyph shapes, code points and optional layout data from a font tag.
// FUNCTION: 0x00963DA0
void GFxFontData::Read(GFxLoadProcess *load, const GFxTagInfo &tag)
{
    GFxStream *in = load->GetStream();
    bool hasShapes = load->IsLoadingFontShapes();

    if (tag.TagType == GFxTag_DefineFont)
    {
        in->LogParse("reading DefineFont\n");

        int offsetTableStart = in->Tell();

        GTL::garray<int> offsets;
        offsets.push_back(in->ReadU16());
        in->LogParse("offset[0] = %d\n", offsets[0]);
        int count = offsets[0] >> 1;
        for (int i = 1; i < count; i++)
        {
            UInt16 offset = in->ReadU16();
            if (offset == 0)
            {
                hasShapes = false;
                break;
            }
            offsets.push_back(offset);
            in->LogParse("offset[%d] = %d\n", i, offsets[i]);
        }

        Glyphs.resize(count);

        if (hasShapes)
        {
            for (int i = 0; i < count; i++)
            {
                int position = offsetTableStart + offsets[i];
                in->SetPosition(position);

                SPInt shapeLength;
                if (i + 1 < count)
                    shapeLength = offsets[i + 1] - offsets[i];
                else
                    shapeLength = tag.TagDataOffset + tag.TagLength - position;

                GPtr<GFxConstShapeNoStyles> shape = *new GFxConstShapeNoStyles;
                shape->Read(load, GFxTag_DefineShape, (UInt)shapeLength, false);

                Glyphs[i] = shape;
            }
        }
        else
            SetGlyphShapesStripped();
    }
    else if ((tag.TagType == GFxTag_DefineFont2) || (tag.TagType == GFxTag_DefineFont3))
    {
        if (tag.TagType == GFxTag_DefineFont2)
            in->LogParse("reading DefineFont2: ");
        else
            in->LogParse("reading DefineFont3: ");

        bool hasLayout = (in->ReadUInt(1) != 0);
        SetHasLayout(hasLayout);

        bool shiftJis = (in->ReadUInt(1) != 0);
        in->ReadUInt(1); // Pixel-alignment flag is unused here.
        bool ansi = (in->ReadUInt(1) != 0);

        if (shiftJis)
            SetCodePage(FF_CodePage_ShiftJis);
        else if (ansi)
            SetCodePage(FF_CodePage_Ansi);
        else
            SetCodePage(FF_CodePage_Unicode);

        bool wideOffsets = (in->ReadUInt(1) != 0);
        SetWideCodes(in->ReadUInt(1) != 0);
        SetItalic(in->ReadUInt(1) != 0);
        SetBold(in->ReadUInt(1) != 0);
        UByte language = in->ReadU8();

        Name = in->ReadStringWithLength();

        int glyphCount = in->ReadU16();

        if (in->IsVerboseParse())
        {
            in->LogParse("  Name = %s, %d glyphs\n", Name ? Name : "(none)", glyphCount);

            const char *codePage = "Unicode";
            if (GetCodePage() == FF_CodePage_ShiftJis)
                codePage = "ShiftJIS";
            else if (GetCodePage() == FF_CodePage_Ansi)
                codePage = "ANSI";

            in->LogParse("  HasLayout = %d, CodePage = %s, Italic = %d, Bold = %d\n", (int)hasLayout, codePage,
                         IsItalic(), IsBold());
            in->LogParse("  LangCode = %d\n", language);
        }

        int offsetTableStart = in->Tell();

        GTL::garray<int> offsets;
        int codeTableOffset;

        int offsetCount = glyphCount;
        if (glyphCount > 0)
        {
            UInt firstOffset = (wideOffsets) ? (UInt)in->ReadU32() : (UInt)in->ReadU16();
            if (firstOffset == 0)
            {
                hasShapes = false;
                offsetCount = 0;
            }
            else
                offsets.push_back(firstOffset);
        }
        if (wideOffsets)
        {
            for (int i = 1; i < offsetCount; i++)
            {
                offsets.push_back(in->ReadU32());
            }
            codeTableOffset = in->ReadU32();
        }
        else
        {
            for (int i = 1; i < offsetCount; i++)
            {
                offsets.push_back(in->ReadU16());
            }
            codeTableOffset = in->ReadU16();
        }

        Glyphs.resize(glyphCount);

        if (hasShapes)
        {
            GFxTagType shapeTag = (tag.TagType == GFxTag_DefineFont2) ? GFxTag_DefineShape2 : tag.TagType;

            if (hasLayout)
            {
                AdvanceTable.resize(glyphCount);
            }

            for (int i = 0; i < glyphCount; i++)
            {
                int position = offsetTableStart + offsets[i];

                in->SetPosition(position);

                SPInt shapeLength;
                if (i + 1 < glyphCount)
                    shapeLength = offsets[i + 1] - offsets[i];
                else
                    shapeLength = codeTableOffset - offsets[i];

                GPtr<GFxConstShapeNoStyles> shape = *new GFxConstShapeNoStyles;
                shape->Read(load, shapeTag, (UInt)shapeLength, false);

                Glyphs[i] = shape;

                if (hasLayout)
                {
                    GRectF bounds;
                    shape->ComputeBound(&bounds);
                    AdvanceEntry &entry = AdvanceTable[i];
                    if (bounds.IsNormal())
                    {
                        Float left = bounds.Left;
                        Float top = bounds.Top;
                        Float width = bounds.Width();
                        Float height = bounds.Height();

                        entry.Left = (SInt16)(left * 20.f);
                        entry.Top = (SInt16)(top * 20.f);
                        entry.Width = (UInt16)(width * 20.f);
                        entry.Height = (UInt16)(height * 20.f);
                    }
                    else
                    {
                        entry.Left = entry.Top = 0;
                        entry.Width = entry.Height = 0;
                    }
                }
            }

            int streamPosition = in->Tell();
            if (codeTableOffset + offsetTableStart != streamPosition)
            {
                return;
            }
        }
        else
        {
            int position = offsetTableStart + codeTableOffset;
            if (position >= in->GetTagEndPosition())
            {
                return;
            }

            in->SetPosition(position);
            SetGlyphShapesStripped();
        }

        ReadCodeTable(in);

        if (hasLayout)
        {
            Float scale = (tag.TagType == GFxTag_DefineFont3) ? 1.0f / 20.0f : 1.0f;

            Ascent = (Float)in->ReadS16() * scale;
            Descent = (Float)in->ReadS16() * scale;
            Leading = (Float)in->ReadS16() * scale;

            if (in->IsVerboseParse())
            {
                in->LogParse("  Ascent = %d, Descent = %d, Leading = %d\n", (int)Ascent, (int)Descent, (int)Leading);
            }

            if (AdvanceTable.size() != Glyphs.size())
                AdvanceTable.resize(Glyphs.size());
            for (UPInt i = 0, n = AdvanceTable.size(); i < n; i++)
            {
                AdvanceEntry &entry = AdvanceTable[i];
                entry.Advance = (Float)in->ReadU16() * scale;
            }

            GRectF ignoredBounds;
            for (UPInt i = 0, n = Glyphs.size(); i < n; i++)
            {
                in->ReadRect(&ignoredBounds);
            }

            int pairCount = in->ReadU16();
            if (in->IsVerboseParse())
            {
                in->LogParse("  KerningCount = %d\n", (int)pairCount);
            }
            for (int i = 0; i < pairCount; i++)
            {
                UInt16 firstChar, secondChar;
                if (AreWideCodes())
                {
                    firstChar = in->ReadU16();
                    secondChar = in->ReadU16();
                }
                else
                {
                    firstChar = in->ReadU8();
                    secondChar = in->ReadU8();
                }
                Float adjustment = (Float)in->ReadS16() * scale;

                KerningPair pair;
                pair.Char0 = firstChar;
                pair.Char1 = secondChar;

                if (in->IsVerboseParse())
                    in->LogParse("     Pair: %d - %d,\tadj = %d\n", (int)firstChar, (int)secondChar, (int)adjustment);

                KerningPairs.add(pair, adjustment);
            }
        }
    }
}

// FUNCTION: 0x009649E0
void GFxFontData::ReadFontInfo(GFxStream *inArg, GFxTagType tagTypeArg)
{
    if (Name)
    {
        GFREE(Name);
        Name = NULL;
    }

    Name = inArg->ReadStringWithLength();

    UByte flagsVar = inArg->ReadU8();

    UByte langCodeVar = 0;
    if (tagTypeArg == GFxTag_DefineFontInfo2)
    {
        langCodeVar = inArg->ReadU8();
        langCodeVar = langCodeVar;
    }

    bool ixelAlignedCharsVar = ((flagsVar & 0x20) != 0);
    bool shiftJisFlagVar = ((flagsVar & 0x10) != 0);
    bool ansiFlagVar = ((flagsVar & 0x08) != 0);

    if (shiftJisFlagVar)
        SetCodePage(FF_CodePage_ShiftJis);
    else if (ansiFlagVar)
        SetCodePage(FF_CodePage_Ansi);
    else
        SetCodePage(FF_CodePage_Unicode);
    GUNUSED(ixelAlignedCharsVar);

    SetItalic((flagsVar & 0x04) != 0);
    SetBold((flagsVar & 0x02) != 0);
    SetWideCodes((flagsVar & 0x01) != 0);

    if (inArg->IsVerboseParse())
    {
        if (tagTypeArg == GFxTag_DefineFontInfo)
            inArg->LogParse("reading DefineFontInfo\n");
        else
            inArg->LogParse("reading DefineFontInfo2\n");
        inArg->LogParse("  Name = %s\n", Name ? Name : "(none)");

        char *codePageVar = "Unicode";
        if (GetCodePage() == FF_CodePage_ShiftJis)
            codePageVar = "ShiftJIS";
        else if (GetCodePage() == FF_CodePage_Ansi)
            codePageVar = "ANSI";

        inArg->LogParse("  CodePage = %s, Italic = %d, Bold = %d\n", codePageVar, IsItalic(), IsBold());
        if (tagTypeArg == GFxTag_DefineFontInfo2)
            inArg->LogParse("  LangCode = %d\n", langCodeVar);
    }

    ReadCodeTable(inArg);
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

// FUNCTION: 0x00964BB0
void GFxFontResource::RemoveDisposeHandler(DisposeHandler *handlerArg)
{
    if (HandlerArrayFlag)
    {
        for (UInt iVar = 0; iVar < pHandlerArray->size(); iVar++)
        {
            if ((*pHandlerArray)[iVar] == handlerArg)
            {

                pHandlerArray->remove(iVar);
                if (pHandlerArray->size() == 1)
                {
                    DisposeHandler *oldHandlerVar = (*pHandlerArray)[0];
                    delete pHandlerArray;
                    pHandler = oldHandlerVar;
                    HandlerArrayFlag = 0;
                    return;
                }
            }
        }
    }
    else if (pHandler == handlerArg)
    {
        pHandler = 0;
    }
}

// FUNCTION: 0x00964CA0
void GFxTextureGlyphData::AddTexture(GFxResourceId textureIdArg, GFxImageResource *imageResArg)
{
    GFxResourcePtr<GFxImageResource> resVar = imageResArg;
    GlyphsTextures.set(textureIdArg, resVar);
}

// FUNCTION: 0x00964D00
void GFxTextureGlyphData::AddTexture(GFxResourceId textureIdArg, const GFxResourceHandle &rhArg)
{
    GFxResourcePtr<GFxImageResource> resVar;
    resVar.SetFromHandle(rhArg);
    GlyphsTextures.set(textureIdArg, resVar);
}

// FUNCTION: 0x00AD9090 `GFxTextureGlyphData::GetTextureGlyph'::`5'::`dynamic atexit destructor for 'dummyTextureGlyph''
