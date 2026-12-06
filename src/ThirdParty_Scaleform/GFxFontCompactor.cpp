// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxFontCompactor.h"
#include "gfx/GMath2D.h"
#include <math.h>
#include "gfx/GFxPathDataStorage.h"

// === FROM GFxFontCompactor.cpp ===

static __forceinline void GrowBounds(int *minX, int *minY, int *maxX, int *maxY, int x, int y)
{
    if (x < *minX)
        *minX = x;
    if (y < *minY)
        *minY = y;
    if (x > *maxX)
        *maxX = x;
    if (y > *maxY)
        *maxY = y;
}

extern bool GFxPairLess(const GFxFontCompactor::KerningPairType &a, const GFxFontCompactor::KerningPairType &b);

// From src/ThirdParty_Scaleform/0x009D7110_FUN_009D7110.cpp
// FUNCTION: 0x009D7110
bool GFxPairLess(const GFxFontCompactor::KerningPairType &a, const GFxFontCompactor::KerningPairType &b)
{
    return a.Char1 == b.Char1 ? a.Char2 < b.Char2 : a.Char1 < b.Char1;
}

// FUNCTION: 0x009D7140
void GFxFontCompactor::computeBounds(int *x1, int *y1, int *x2, int *y2) const
{
    *x1 = 0x3FFF;
    *y1 = 0x3FFF;
    *x2 = -0x3FFF;
    *y2 = -0x3FFF;
    for (UInt c = 0; c < TmpContours.size(); ++c)
    {
        const ContourType &contour = TmpContours[c];
        VertexType last = TmpVertices[contour.DataStart];
        last.x >>= 1;
        int y = last.y;
        int x = last.x;
        GrowBounds(x1, y1, x2, y2, x, y);
        for (UInt k = 1; k < contour.DataSize; ++k)
        {
            const VertexType *ctrl = &TmpVertices[contour.DataStart + k];
            if (ctrl->x & 1)
            {
                const VertexType *end = &TmpVertices[contour.DataStart + (++k)];
                int endX = end->x >> 1;
                Float t = GMath2D::CalcQuadCurveExtremum(Float(x), Float(ctrl->x >> 1), Float(endX));
                Float px, py;
                if (t > 0.0f && t < 1.0f)
                {
                    GMath2D::CalcPointOnQuadCurve(Float(x), Float(y), Float(ctrl->x >> 1), Float(ctrl->y),
                                                  Float(end->x >> 1), Float(end->y), t, &px, &py);
                    int roundedY = (int)((Float)floor(py) + 0.5);
                    int roundedX = (int)((Float)floor(px) + 0.5);
                    GrowBounds(x1, y1, x2, y2, roundedX, roundedY);
                }
                int endY = end->y;
                t = GMath2D::CalcQuadCurveExtremum(Float(y), Float(ctrl->y), Float(endY));
                if (t > 0.0f && t < 1.0f)
                {
                    GMath2D::CalcPointOnQuadCurve(Float(x), Float(y), Float(ctrl->x >> 1), Float(ctrl->y),
                                                  Float(end->x >> 1), Float(end->y), t, &px, &py);
                    int roundedY = (int)((Float)floor(py) + 0.5);
                    int roundedX = (int)((Float)floor(px) + 0.5);
                    GrowBounds(x1, y1, x2, y2, roundedX, roundedY);
                }
                last = *end;
            }
            else
                last = *ctrl;
            last.x >>= 1;
            y = last.y;
            x = last.x;
            GrowBounds(x1, y1, x2, y2, x, y);
        }
    }
}

// From src/ThirdParty_Scaleform/0x009D7590_FUN_009D7590.cpp
// FUNCTION: 0x009D7590
void GFxFontCompactor::StartGlyph()
{
    TmpVertices.removeAll();
    TmpContours.removeAll();
}

static __forceinline UInt GFx_SkipSInt15(UInt x)
{
    UByte b = (UByte)x;
    if (b & 1)
        return 2;
    return 1;
}

template <>
__declspec(noalias) UInt GFxPathDataDecoder<GFxFontCompactor::ContainerType>::ReadUInt30(UInt pos, UInt *v) const;

// FUNCTION: 0x009D75A0
UInt GFxFontCompactor::navigateToEndGlyph(UInt pos) const
{
    const GFxPathDataDecoder<GFxFontCompactor::ContainerType> &decoder = Decoder;
    UInt count, value;
    UByte rawEdge[12];
    pos += decoder.ReadSInt15(pos, (SInt *)&count);
    pos += decoder.ReadSInt15(pos, (SInt *)&count);
    pos += decoder.ReadSInt15(pos, (SInt *)&count);
    pos += decoder.ReadSInt15(pos, (SInt *)&count);
    pos += decoder.ReadUInt15(pos, &count);
    if (count)
    {
        struct BlockAccess
        {
            UInt size, numBlocks, maxBlocks;
            UByte **blocks;
        };
        UByte **pages = reinterpret_cast<const BlockAccess *>(decoder.Data)->blocks;
        do
        {
            --count;
            pos += GFx_SkipSInt15(pages[pos >> 12][pos & 0xfff]);
            pos += GFx_SkipSInt15(pages[pos >> 12][pos & 0xfff]);
            pos += decoder.ReadUInt30(pos, &value);
            if (!(value & 1))
            {
                value >>= 1;
                while (value--)
                    pos += decoder.ReadRawEdge(pos, rawEdge);
            }
        } while (count);
    }
    return pos;
}

// FUNCTION: 0x009D76C0
bool GFxFontCompactor::contoursEqual(UInt pos, const GFxFontCompactor *other, UInt otherPos) const
{
    struct
    {
        UInt otherCount;
        UInt count;
    } edges;
    UByte left[12];
    UByte right[12];
    const GFxPathDataDecoder<ContainerType> *decoders[2];
    decoders[0] = &Decoder;
    UInt next = decoders[0]->ReadUInt30(pos, &edges.count) + pos;
    decoders[1] = &other->Decoder;
    UInt otherNext = decoders[1]->ReadUInt30(otherPos, &edges.otherCount) + otherPos;
    if (edges.count != edges.otherCount)
        return false;

    edges.count >>= 1;
    while (edges.count--)
    {
        UInt length = decoders[0]->ReadRawEdge(next, left);
        edges.otherCount = decoders[1]->ReadRawEdge(otherNext, right);
        if (length != edges.otherCount || memcmp(left, right, length) != 0)
            return false;
        next += length;
        otherNext += edges.otherCount;
    }
    return true;
}

// FUNCTION: 0x009D7830
UPInt GFxFontCompactor::computeContourHash(UInt pos) const
{
    UInt count;
    UByte bytes[12];
    UPInt hash = 0;
    pos += Decoder.ReadUInt30(pos, &count);
    count >>= 1;
    while (count != 0)
    {
        --count;
        UInt size = Decoder.ReadRawEdge(pos, bytes);
        pos += size;
        for (UInt i = 0; i < size; ++i)
            hash = bytes[i] ^ (hash * 33);
    }
    return hash;
}

// From src/ThirdParty_Scaleform/0x009D78C0_FUN_009D78C0.cpp
// FUNCTION: 0x009D78C0
void GFxFontCompactor::SetAdvance(UInt glyphIndex, SInt16 advance)
{
    if (glyphIndex < GlyphInfoTable.size())
        GlyphInfoTable[glyphIndex].AdvanceX = (UInt16)advance;
}

// FUNCTION: 0x009D78F0 std::ghash_set<GFxFontCompactor::ContourKeyType,GFxFontCompactor::ContourKeyType,GFxFontCompactor::ContourKeyType,std::ghashset_cached_entry<GFxFontCompactor::ContourKeyType,GFxFontCompactor::ContourKeyType> >::clear

// FUNCTION: 0x009D7930 GPodBVector<GFxFontCompactor::ContourType,6>::allocateBlock

// FUNCTION: 0x009D79A0 GPodBVector<unsigned char,12>::allocateBlock

// The bounding box of the glyph being built: its on-curve points, plus the
// extrema of each quadratic segment (an odd x marks a control point).
// FUNCTION: 0x009D7A10 GFxPathDataEncoder<GPodBVector<unsigned char,12> >::UpdateUInt32Fixlen
template <class ContainerType> void GFxPathDataEncoder<ContainerType>::UpdateUInt32Fixlen(UInt pos, UInt32 v)
{
    (*Data)[pos] = UByte(v);
    (*Data)[pos + 1] = UByte(v >> 8);
    (*Data)[pos + 2] = UByte(v >> 16);
    (*Data)[pos + 3] = UByte(v >> 24);
}

// FUNCTION: 0x009D7AA0 GAlg::QuickSort<GPodBVector<GFxFontCompactor::KerningPairType,6>,bool (__cdecl*)(GFxFontCompactor::KerningPairType const &,GFxFontCompactor::KerningPairType const &)>
template void GAlg::QuickSort<GPodBVector<GFxFontCompactor::KerningPairType, 6>,
                              bool (*)(const GFxFontCompactor::KerningPairType &,
                                       const GFxFontCompactor::KerningPairType &)>(
    GPodBVector<GFxFontCompactor::KerningPairType, 6> &,
    bool (*)(const GFxFontCompactor::KerningPairType &, const GFxFontCompactor::KerningPairType &), int);

// The contour and glyph key hashes have the same layout; the linker keeps
// one add for both.
// FUNCTION: 0x009D7F40 std::ghash_set<GFxFontCompactor::ContourKeyType>::add
template void GFxFontCompactor::ContourHashType::add<GFxFontCompactor::ContourKeyType>(
    const GFxFontCompactor::ContourKeyType &, size_t);

// Inserts a two-byte value into a chained hash table.
// From src/ThirdParty_Scaleform/0x009D8080_FUN_009D8080.cpp
// FUNCTION: 0x009D8080 std::ghash_set<unsigned short>::add
template void GTL::ghash_set<UInt16>::add<UInt16>(const UInt16 &, size_t);

// Hash-table lookup: walks the chain of entries starting at slot idx.
// From src/ThirdParty_Scaleform/0x009D8190_FUN_009D8190.cpp
// FUNCTION: 0x009D8190 std::ghash_set<unsigned short>::find_index_core
template SPInt GTL::ghash_set<UInt16>::find_index_core<UInt16>(const UInt16 &, size_t) const;

// From src/ThirdParty_Scaleform/0x009D81E0_FUN_009D81E0.cpp
// FUNCTION: 0x009D81E0
UPInt GFxFontCompactor::computeGlyphHash(UInt pos) const
{
    UPInt result = 0;
    UInt end = navigateToEndGlyph(pos);
    if (pos < end)
    {
        do
        {
            result = (UPInt)(*Decoder.Data)[pos] ^ (result * 33);
            ++pos;
        } while (pos < end);
    }
    return result;
}

// Compares two compacted glyph ranges in paged byte arrays.
// From src/ThirdParty_Scaleform/0x009D8230_FUN_009D8230.cpp
// FUNCTION: 0x009D8230
bool GFxFontCompactor::glyphsEqual(UInt pos1, const GFxFontCompactor *p2, UInt pos2) const
{
    UInt start = pos1;
    UInt end = navigateToEndGlyph(start);
    UInt otherEnd = p2->navigateToEndGlyph(pos2);
    if (end - start != otherEnd - pos2)
        return false;
    if (start < end)
    {
        do
        {
            if ((*Decoder.Data)[start] != (*p2->Decoder.Data)[pos2])
                return false;
            ++start;
            ++pos2;
        } while (start < end);
    }
    return true;
}

// Writes three 16-bit font metric values into paged storage at FontStartPos.
// From src/ThirdParty_Scaleform/0x009D82D0_FUN_009D82D0.cpp
// FUNCTION: 0x009D82D0
void GFxFontCompactor::SetFontMetrics(int ascent, int descent, int leading)
{
    UInt pos = FontStartPos + 4;
    (*Encoder.Data)[pos] = UByte(ascent);
    ++pos;
    (*Encoder.Data)[pos] = UByte(ascent >> 8);
    pos = FontStartPos + 6;
    (*Encoder.Data)[pos] = UByte(descent);
    ++pos;
    (*Encoder.Data)[pos] = UByte(descent >> 8);
    pos = FontStartPos + 8;
    (*Encoder.Data)[pos] = UByte(leading);
    ++pos;
    (*Encoder.Data)[pos] = UByte(leading >> 8);
}

// Hashes two bytes in reverse order and inserts into the U16 hash table.
// From src/ThirdParty_Scaleform/0x009D83A0_FUN_009D83A0.cpp
// FUNCTION: 0x009D83A0 std::ghash_set<unsigned short>::add
template void GTL::ghash_set<UInt16>::add(const UInt16 &);

// FUNCTION: 0x009D83D0 std::ghash_set<unsigned short>::find_index<unsigned short>

// FUNCTION: 0x009D8420 std::ghash_set<GFxFontCompactor::GlyphKeyType,GFxFontCompactor::GlyphKeyType,GFxFontCompactor::GlyphKeyType,std::ghashset_cached_entry<GFxFontCompactor::GlyphKeyType,GFxFontCompactor::GlyphKeyType> >::set_raw_capacity
// FUNCTION: 0x009D86C0 std::ghash_set<GFxFontCompactor::ContourKeyType,GFxFontCompactor::ContourKeyType,GFxFontCompactor::ContourKeyType,std::ghashset_cached_entry<GFxFontCompactor::ContourKeyType,GFxFontCompactor::ContourKeyType> >::find_index_core<GFxFontCompactor::ContourKeyType>
// FUNCTION: 0x009D9A30 std::ghash_set<GFxFontCompactor::GlyphKeyType,GFxFontCompactor::GlyphKeyType,GFxFontCompactor::GlyphKeyType,std::ghashset_cached_entry<GFxFontCompactor::GlyphKeyType,GFxFontCompactor::GlyphKeyType> >::find_index_core<GFxFontCompactor::GlyphKeyType>
// FUNCTION: 0x009D8570 std::ghash_set<unsigned short>::set_raw_capacity
template void GTL::ghash_set<UInt16>::set_raw_capacity(size_t);

// FUNCTION: 0x009D8730
GFxFontCompactor::GFxFontCompactor(ContainerType *container) : Encoder(*container), Decoder(*container)
{
}

// FUNCTION: 0x009D87C0
GFxFontCompactor::~GFxFontCompactor() throw()
{
}

// FUNCTION: 0x009D8820 GPodBVector<unsigned char,12>::add

typedef GFxPathDataEncoder<GPodBVector<UByte, 12> > FontPathEncoder;

// FUNCTION: 0x009D8860
template <> void FontPathEncoder::WriteUInt16fixlen(UInt value)
{
    Data->add(static_cast<UByte>(value));
    Data->add(static_cast<UByte>(value >> 8));
}

// FUNCTION: 0x009D88D0
template <> void FontPathEncoder::WriteUInt32fixlen(UInt32 value)
{
    Data->add(static_cast<UByte>(value));
    Data->add(static_cast<UByte>(value >> 8));
    Data->add(static_cast<UByte>(value >> 16));
    Data->add(static_cast<UByte>(value >> 24));
}

// FUNCTION: 0x009D89B0
template <> void FontPathEncoder::WriteSInt16fixlen(SInt value)
{
    Data->add(static_cast<UByte>(value));
    Data->add(static_cast<UByte>(value >> 8));
}

// Writes an unsigned value of up to 15 bits in one or two bytes.
// FUNCTION: 0x009D8A20
template <> UInt FontPathEncoder::WriteUInt15(UInt value)
{
    if (value <= 0x7f)
    {
        Data->add(static_cast<UByte>(value << 1));
        return 1;
    }
    Data->add(static_cast<UByte>((value << 1) | 1));
    Data->add(static_cast<UByte>(value >> 7));
    return 2;
}

// FUNCTION: 0x009D8AD0
template <> UInt FontPathEncoder::WriteUInt30(UInt value)
{
    if (value <= 0x3f)
    {
        Data->add(static_cast<UByte>(value << 2));
        return 1;
    }
    if (value <= 0x3fff)
    {
        Data->add(static_cast<UByte>((value << 2) | 1));
        Data->add(static_cast<UByte>(value >> 6));
        return 2;
    }
    if (value <= 0x3fffff)
    {
        Data->push_back(static_cast<UByte>((value << 2) | 2));
        Data->push_back(static_cast<UByte>(value >> 6));
        Data->push_back(static_cast<UByte>(value >> 14));
        return 3;
    }
    Data->push_back(static_cast<UByte>((value << 2) | 3));
    Data->push_back(static_cast<UByte>(value >> 6));
    Data->push_back(static_cast<UByte>(value >> 14));
    Data->push_back(static_cast<UByte>(value >> 22));
    return 4;
}

// FUNCTION: 0x009D8C50
template <> UInt FontPathEncoder::WriteSInt30(SInt value)
{
    if (static_cast<UInt>(value) + 64 <= 127)
    {
        Data->add(static_cast<UByte>(static_cast<UInt>(value) << 1));
        return 1;
    }
    Data->add(static_cast<UByte>((static_cast<UInt>(value) << 1) | 1));
    Data->add(static_cast<UByte>(value >> 7));
    return 2;
}

// FUNCTION: 0x009D8D00
template <> UInt FontPathEncoder::WriteHLine(SInt value)
{
    if (static_cast<UInt>(value) + 0x800 <= 0xfff)
    {
        Data->add(static_cast<UByte>((static_cast<UInt>(value) << 4) | 0));
        Data->add(static_cast<UByte>(value >> 4));
        return 2;
    }
    Data->add(static_cast<UByte>((static_cast<UInt>(value) << 4) | 1));
    Data->add(static_cast<UByte>(value >> 4));
    Data->add(static_cast<UByte>(value >> 12));
    return 3;
}

// FUNCTION: 0x009D8E20
template <> UInt FontPathEncoder::WriteVLine(SInt value)
{
    if (static_cast<UInt>(value) + 0x800 <= 0xfff)
    {
        Data->add(static_cast<UByte>((static_cast<UInt>(value) << 4) | 2));
        Data->add(static_cast<UByte>(value >> 4));
        return 2;
    }
    Data->add(static_cast<UByte>((static_cast<UInt>(value) << 4) | 3));
    Data->add(static_cast<UByte>(value >> 4));
    Data->add(static_cast<UByte>(value >> 12));
    return 3;
}

// === FROM GFxPathDataEncoder.cpp ===

template __declspec(noinline) void GPodBVector<UByte, 12>::push_back(const UByte &);

// FUNCTION: 0x009D8F50
template <> UInt FontPathEncoder::WriteLine(SInt x, SInt y)
{
    if (static_cast<UInt>(x) + 32 <= 63 && static_cast<UInt>(y) + 32 <= 63)
    {
        Data->push_back(static_cast<UByte>((static_cast<UInt>(x) << 4) | 4));
        Data->push_back(static_cast<UByte>(((x >> 4) & 3) | (static_cast<UInt>(y) << 2)));
        return 2;
    }
    if (static_cast<UInt>(x) + 512 <= 1023 && static_cast<UInt>(y) + 512 <= 1023)
    {
        Data->push_back(static_cast<UByte>((static_cast<UInt>(x) << 4) | 5));
        Data->push_back(static_cast<UByte>(((x >> 4) & 63) | (static_cast<UInt>(y) << 6)));
        Data->push_back(static_cast<UByte>(y >> 2));
        return 3;
    }
    if (static_cast<UInt>(x) + 8192 <= 16383 && static_cast<UInt>(y) + 8192 <= 16383)
    {
        Data->push_back(static_cast<UByte>((static_cast<UInt>(x) << 4) | 6));
        Data->push_back(static_cast<UByte>(x >> 4));
        Data->push_back(static_cast<UByte>(((x >> 12) & 3) | (static_cast<UInt>(y) << 2)));
        Data->push_back(static_cast<UByte>(y >> 6));
        return 4;
    }
    Data->add(static_cast<UByte>((static_cast<UInt>(x) << 4) | 7));
    Data->add(static_cast<UByte>(x >> 4));
    Data->add(static_cast<UByte>(((x >> 12) & 63) | (static_cast<UInt>(y) << 6)));
    Data->add(static_cast<UByte>(y >> 2));
    Data->add(static_cast<UByte>(y >> 10));
    return 5;
}

typedef GFxPathDataEncoder<GPodBVector<UByte, 12> > FontPathEncoder;

// FUNCTION: 0x009D91E0
template <> UInt FontPathEncoder::WriteQuad(SInt cx, SInt cy, SInt ax, SInt ay)
{
    SInt minV = cx, maxV = cx;
    if (cy < minV)
        minV = cy;
    if (cy > maxV)
        maxV = cy;
    if (ax < minV)
        minV = ax;
    if (ax > maxV)
        maxV = ax;
    if (ay < minV)
        minV = ay;
    if (ay > maxV)
        maxV = ay;

    if (minV >= -16 && maxV <= 15)
    {
        Data->add(UByte(8 | (cx << 4)));
        Data->add(UByte(((((cx >> 4) & 1) | (cy << 1)) & 63) | (ax << 6)));
        Data->add(UByte(((ax >> 2) & 7) | (ay << 3)));
        return 3;
    }
    if (minV >= -64 && maxV <= 63)
    {
        Data->add(UByte(9 | (cx << 4)));
        Data->add(UByte(((cx >> 4) & 7) | (cy << 3)));
        Data->add(UByte(((cy >> 5) & 3) | (ax << 2)));
        Data->add(UByte(((ax >> 6) & 1) | (ay << 1)));
        return 4;
    }
    if (minV >= -256 && maxV <= 255)
    {
        Data->add(UByte(10 | (cx << 4)));
        Data->add(UByte(((cx >> 4) & 31) | (cy << 5)));
        Data->add(UByte(((cy >> 3) & 63) | (ax << 6)));
        Data->add(UByte(((ax >> 2) & 127) | (ay << 7)));
        Data->add(UByte(ay >> 1));
        return 5;
    }
    if (minV >= -1024 && maxV <= 1023)
    {
        Data->add(UByte(11 | (cx << 4)));
        Data->add(UByte(((cx >> 4) & 127) | (cy << 7)));
        Data->add(UByte(cy >> 1));
        Data->add(UByte(((cy >> 9) & 3) | (ax << 2)));
        Data->add(UByte(((ax >> 6) & 31) | (ay << 5)));
        Data->add(UByte(ay >> 3));
        return 6;
    }
    if (minV >= -4096 && maxV <= 4095)
    {
        Data->add(UByte(12 | (cx << 4)));
        Data->add(UByte(cx >> 4));
        Data->add(UByte(((cx >> 12) & 1) | (cy << 1)));
        Data->add(UByte(((cy >> 7) & 63) | (ax << 6)));
        Data->add(UByte(ax >> 2));
        Data->add(UByte(((ax >> 10) & 7) | (ay << 3)));
        Data->add(UByte(ay >> 5));
        return 7;
    }
    if (minV >= -16384 && maxV <= 16383)
    {
        Data->add(UByte(13 | (cx << 4)));
        Data->add(UByte(cx >> 4));
        Data->add(UByte(((cx >> 12) & 7) | (cy << 3)));
        Data->add(UByte(cy >> 5));
        Data->add(UByte(((cy >> 13) & 3) | (ax << 2)));
        Data->add(UByte(ax >> 6));
        Data->add(UByte(((ax >> 14) & 1) | (ay << 1)));
        Data->add(UByte(ay >> 7));
        return 8;
    }
    if (minV >= -65536 && maxV <= 65535)
    {
        Data->add(UByte(14 | (cx << 4)));
        Data->add(UByte(cx >> 4));
        Data->add(UByte(((cx >> 12) & 31) | (cy << 5)));
        Data->add(UByte(cy >> 3));
        Data->add(UByte(((cy >> 11) & 63) | (ax << 6)));
        Data->add(UByte(ax >> 2));
        Data->add(UByte(((ax >> 10) & 127) | (ay << 7)));
        Data->add(UByte(ay >> 1));
        Data->add(UByte(ay >> 9));
        return 9;
    }
    Data->add(UByte(15 | (cx << 4)));
    Data->add(UByte(cx >> 4));
    Data->add(UByte(((cx >> 12) & 127) | (cy << 7)));
    Data->add(UByte(cy >> 1));
    Data->add(UByte(cy >> 9));
    Data->add(UByte(((cy >> 17) & 3) | (ax << 2)));
    Data->add(UByte(ax >> 6));
    Data->add(UByte(((ax >> 14) & 31) | (ay << 5)));
    Data->add(UByte(ay >> 3));
    Data->add(UByte(ay >> 11));
    return 10;
}

// Normalizes the most recently added glyph contour in GFxFontCompactor.
// FUNCTION: 0x009D9AC0
void GFxFontCompactor::normalizeLastContour()
{
    ContourType &c = TmpContours.last();
    VertexType v2 = TmpVertices.last();
    VertexType v1;
    if ((v2.x & 1) == 0)
    {
        v1 = TmpVertices[c.DataStart];
        if (v1.x == v2.x && v1.y == v2.y)
        {
            --c.DataSize;
            TmpVertices.removeLast();
        }
    }

    if (c.DataSize < 3)
    {
        TmpVertices.cutAt(c.DataStart);
        TmpContours.removeLast();
        return;
    }

    unsigned start = 0;
    int minX = TmpVertices[c.DataStart].x >> 1;
    int minY = TmpVertices[c.DataStart].y;
    unsigned i;
    for (i = 1; i < c.DataSize; ++i)
    {
        v1 = TmpVertices[c.DataStart + i];
        if (v1.x & 1)
        {
            ++i;
        }
        else
        {
            if (v1.y < minY)
            {
                minY = v1.y;
                start = i;
            }
            else if (v1.y == minY && (v1.x >> 1) < minX)
            {
                minX = v1.x;
                start = i;
            }
        }
    }

    if (start == 0)
        return;

    TmpVertices2.removeAll();
    v1 = TmpVertices[c.DataStart + start];
    v1.x &= ~1;
    TmpVertices2.add(v1);

    for (i = 1; i < c.DataSize; ++i)
    {
        ++start;
        v1 = TmpVertices[c.DataStart + start % c.DataSize];
        if (v1.x & 1)
        {
            ++start;
            ++i;
            v2 = TmpVertices[c.DataStart + start % c.DataSize];
            TmpVertices2.add(v1);
            TmpVertices2.add(v2);
        }
        else
        {
            if ((TmpVertices2.last().x & ~1) != (v1.x & ~1) || v1.y != TmpVertices2.last().y)
            {
                TmpVertices2.add(v1);
            }
        }
    }

    TmpVertices.cutAt(c.DataStart);
    for (i = 0; i < TmpVertices2.size(); ++i)
    {
        TmpVertices.add(TmpVertices2[i]);
    }
    c.DataSize = TmpVertices2.size();
}

// Appends a quadratic Bezier segment to the current glyph contour, collapsing
// nearly collinear curves to LineTo.
// FUNCTION: 0x009D9E80
void GFxFontCompactor::MoveTo(SInt16 x, SInt16 y)
{
    if (TmpContours.size())
        normalizeLastContour();

    ContourType c;
    c.DataStart = TmpVertices.size();
    c.DataSize = 1;
    TmpContours.add(c);

    VertexType v;
    v.x = x << 1;
    v.y = y;
    TmpVertices.add(v);
}

// FUNCTION: 0x009D9F10
void GFxFontCompactor::LineTo(SInt16 x, SInt16 y)
{
    VertexType v;
    if (TmpContours.last().DataSize)
    {
        v = TmpVertices.last();
        if (x == (v.x >> 1) && y == v.y)
            return;
    }
    v.x = SInt16(x << 1);
    v.y = y;
    TmpVertices.add(v);
    TmpContours.last().DataSize++;
}

// FUNCTION: 0x009D9FD0
void GFxFontCompactor::QuadTo(SInt16 cx, SInt16 cy, SInt16 ax, SInt16 ay)
{
    VertexType t;
    if (TmpContours.last().DataSize)
    {
        t = TmpVertices.last();
        t.x >>= 1;
        int cp = (cx - ax) * (ay - t.y) - (cy - ay) * (ax - t.x);
        if (cp < 0)
            cp = -cp;
        if (cp <= 5)
        {
            LineTo(ax, ay);
            return;
        }
    }
    t.x = SInt16((cx << 1) | 1);
    t.y = cy;
    TmpVertices.add(t);
    t.x = SInt16((ax << 1) | 1);
    t.y = ay;
    TmpVertices.add(t);
    TmpContours.last().DataSize += 2;
}

// FUNCTION: 0x009DA110
void GFxFontCompactor::AssignGlyphCode(UInt glyphIndex, UInt code)
{
    if (glyphIndex < GlyphInfoTable.size())
    {
        GlyphInfoTable[glyphIndex].GlyphCode = (UInt16)code;
        if (GlyphCodes.get((UInt16)code) == 0)
            GlyphCodes.add((UInt16)code);
    }
}

// FUNCTION: 0x009DA170
void GFxFontCompactor::AddKerningPair(UInt char1, UInt char2, int adjustment)
{
    if (GlyphCodes.get(UInt16(char1)) && GlyphCodes.get(UInt16(char2)))
    {
        KerningPairType kp;
        kp.Char1 = UInt16(char1);
        kp.Char2 = UInt16(char2);
        kp.Adjustment = adjustment;
        KerningTable.add(kp);
    }
}

// Serializes the glyph info table and sorted kerning table at the end of a compacted font.
// From src/ThirdParty_Scaleform/0x009DA220_FUN_009DA220.cpp
// FUNCTION: 0x009DA220
void GFxFontCompactor::EndFont()
{
    UInt i;
    for (i = 0; i < GlyphInfoTable.size(); ++i)
    {
        const GlyphInfoType &gi = GlyphInfoTable[i];
        UInt a = gi.GlyphCode;
        Encoder.WriteChar(UByte(a));
        a >>= 8;
        Encoder.WriteChar(UByte(a));
        SInt b = (SInt16)gi.AdvanceX;
        Encoder.WriteChar(UByte(b));
        b >>= 8;
        Encoder.WriteChar(UByte(b));
        Encoder.WriteUInt32fixlen(gi.GlobalOffset);
    }
    GAlg::QuickSort(KerningTable, GFxPairLess);
    Encoder.WriteUInt30(KerningTable.size());
    for (i = 0; i < KerningTable.size(); ++i)
    {
        const KerningPairType &kp = KerningTable[i];
        UInt a = kp.Char1;
        Encoder.WriteChar(UByte(a));
        a >>= 8;
        Encoder.WriteChar(UByte(a));
        UInt b = kp.Char2;
        Encoder.WriteChar(UByte(b));
        b >>= 8;
        Encoder.WriteChar(UByte(b));
        SInt c = kp.Adjustment;
        Encoder.WriteChar(UByte(c));
        c >>= 8;
        Encoder.WriteChar(UByte(c));
    }
}

// Writes the font header: the name, flags, nominal size and metrics, then
// room for the glyph count and the glyph-table position, and empties the
// per-font tables.
// FUNCTION: 0x009DA6E0
void GFxFontCompactor::StartFont(const char *name, UInt flags, UInt nominalSize, int ascent, int descent, int leading)
{
    while (*name)
        Encoder.WriteChar(*name++);
    Encoder.WriteChar(0);

    FontStartPos = Encoder.GetSize();
    Encoder.WriteUInt16fixlen(flags);
    Encoder.WriteUInt16fixlen(nominalSize);
    Encoder.WriteSInt16fixlen(ascent);
    Encoder.WriteSInt16fixlen(descent);
    Encoder.WriteSInt16fixlen(leading);

    FontNumGlyphs = 0;
    FontTotalGlyphBytes = 0;
    FontMetricsPos = Encoder.GetSize();
    Encoder.WriteUInt32fixlen(0);
    Encoder.WriteUInt32fixlen(0);

    GlyphCodes.clear();
    GlyphInfoTable.removeAll();
    KerningTable.removeAll();
}

// FUNCTION: 0x009DA7E0
void GFxFontCompactor::EndGlyph(bool mergeContours)
{
    GlyphInfoType glyphInfo;
    glyphInfo.GlyphCode = (UInt16)FontNumGlyphs;
    glyphInfo.AdvanceX = 0;
    glyphInfo.GlobalOffset = Encoder.GetSize();

    if (TmpContours.size())
    {
        normalizeLastContour();
    }

    {
        int x1, y1, x2, y2;
        computeBounds(&x1, &y1, &x2, &y2);
        Encoder.WriteSInt30(x1);
        Encoder.WriteSInt30(y1);
        Encoder.WriteSInt30(x2);
        Encoder.WriteSInt30(y2);
    }
    Encoder.WriteUInt15(TmpContours.size());

    bool newContour = false;
    if (TmpContours.size())
    {
        for (UInt i = 0; i < TmpContours.size(); ++i)
        {
            const ContourType &c = TmpContours[i];
            UInt numEdges = 0;
            for (UInt j = 1; j < c.DataSize; ++j)
            {
                ++numEdges;
                if (TmpVertices[c.DataStart + j].x & 1)
                    ++j;
            }

            const VertexType &v0 = TmpVertices[c.DataStart];
            int x = v0.x >> 1;
            int y = v0.y;
            Encoder.WriteSInt30(x);
            Encoder.WriteSInt30(y);
            UInt contourStart = Encoder.GetSize();
            Encoder.WriteUInt30(numEdges << 1);

            for (UInt j = 1; j < c.DataSize; ++j)
            {
                const VertexType &v1 = TmpVertices[c.DataStart + j];
                if (v1.x & 1)
                {
                    const VertexType &v2 = TmpVertices[c.DataStart + ++j];
                    int cx = v1.x >> 1;
                    int cy = v1.y;
                    int ax = v2.x >> 1;
                    int ay = v2.y;
                    Encoder.WriteQuad(cx - x, cy - y, ax - cx, ay - cy);
                    x = ax;
                    y = ay;
                }
                else
                {
                    int ax = v1.x >> 1;
                    int ay = v1.y;
                    if (ax == x)
                        Encoder.WriteVLine(ay - y);
                    else if (ay == y)
                        Encoder.WriteHLine(ax - x);
                    else
                        Encoder.WriteLine(ax - x, ay - y);
                    x = ax;
                    y = ay;
                }
            }

            if (mergeContours)
            {
                ContourKeyType key(this, computeContourHash(contourStart), contourStart);
                const ContourKeyType *found = ContourHash.get(key);
                if (found)
                {
                    Encoder.CutAt(contourStart);
                    Encoder.WriteUInt30((found->DataStart << 1) | 1);
                }
                else
                {
                    ContourHash.add(key);
                    newContour = true;
                }
            }
        }
    }

    ++FontNumGlyphs;

    UInt glyphStart = glyphInfo.GlobalOffset;
    if (mergeContours && !newContour)
    {
        GlyphKeyType key(this, computeGlyphHash(glyphStart), glyphStart);
        const GlyphKeyType *found = GlyphHash.get(key);
        if (found)
        {
            Encoder.CutAt(glyphStart);
            glyphInfo.GlobalOffset = found->DataStart;
        }
        else
        {
            GlyphHash.add(key);
        }
    }

    FontTotalGlyphBytes += Encoder.GetSize() - glyphStart;
    Encoder.UpdateUInt32Fixlen(FontMetricsPos, FontNumGlyphs);
    Encoder.UpdateUInt32Fixlen(FontMetricsPos + 4, FontTotalGlyphBytes);
    GlyphInfoTable.add(glyphInfo);
}
