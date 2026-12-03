// The original translation unit of the object 0x00000000..0xFFFFFFFF (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxFontCompactor.h"
#include "gfx/GFxFontResource.h"
#include "gfx/GFxLoadProcess.h"
#include "gfx/GFxStream.h"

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

// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GContainers.h"
#include "GRefCountBaseImpl.h"
#include "GFxResource.h"

struct PageTable
{
    int pad[3];
    unsigned char **pages;
};

struct Reader
{
    PageTable *object;
    int pad04;
    unsigned GetByte(unsigned index) const;
};

struct Decoder
{
    PageTable *table;
    unsigned unk04;
    unsigned short unk08, unk0A, unk0C, unk0E;
    int decode(unsigned value, unsigned *out);
    void FUN_0095F1A0(unsigned idx);
    void FUN_0095E000();
};

struct FUN_00960A10_owner
{
    int pad0[4];
    Reader reader;
    unsigned unk18;
    void FUN_00960A10(unsigned index, Decoder *decoder);
};

template <class Buffer> struct FUN_0095E070_Data
{
    const Buffer *buffer;

    __forceinline unsigned Read32(unsigned offset) const
    {
        unsigned value = unsigned((*buffer)[offset + 3]) << 24;
        value |= unsigned((*buffer)[offset + 2]) << 16;
        value |= unsigned((*buffer)[offset + 1]) << 8;
        value |= (*buffer)[offset];
        return value;
    }
};

struct FUN_0095F310_Data
{
    void FUN_0095F370(int start);
};

// Reads the glyph's little-endian offset and initializes its contour decoder.

struct RefPayload
{
    int count;
    GFxResource *object;
};

struct RefInput
{
    void ***base;
    RefPayload *payload;
};

class ResourceRef
{
  public:
    void *vtable;
    int unk4;
    GFxResource *unk8;
    void Assign(const RefInput &);
};

struct HashObject
{
    unsigned FUN_00961670(unsigned);
};

struct GFxRecord4
{
    int unk0;
    ResourceRef value;
    GFxRecord4 &operator=(const GFxRecord4 &);
};

struct Table
{
    unsigned count, mask;
    GFxRecord4 entries[1];
};

class FUN_00961DC0_Context
{
  public:
    Table *table;
    void FUN_00961DC0(unsigned);
    void FUN_00963600(const RefInput &, unsigned);
};

// Inserts a resource reference into the hash table.

struct ResourceValue
{
    int unk0;
    GFxResource *unk4;
};

struct HashEntry
{
    unsigned next;
    unsigned value;
    ResourceValue resource;
};

struct HashTableData
{
    unsigned unk0;
    unsigned mask;
    HashEntry entries[1];
};

struct HashArg
{
    const unsigned *key;
    ResourceValue *value;
};

struct HashTable
{
    HashTableData *data;
    unsigned FUN_00961B90(const unsigned *const *, unsigned) const;
    void FUN_00963600(HashArg *, unsigned);
    void FUN_00963CF0(HashArg *);
};

// Inserts or replaces a resource value for a hashed key.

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

template Float GFxCompactedFont<GPodVector<UByte> >::GetKerningAdjustment(UInt lastCode, UInt thisCode) const;

// FUNCTION: 0x0095F370
template <> void GFxCompactedFont<GPodVector<UByte> >::GlyphReader::ReadGlyph(UInt start)
{
    ReadBounds(start);
    pos += PathDecoder.ReadUInt15(pos, &contours);
    NextContour();
}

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
void FUN_00960A10_owner::FUN_00960A10(unsigned index, Decoder *decoder)
{
    unsigned value = reader.GetByte(unk18 + index * 8 + 4);
    decoder->FUN_0095F1A0(value);
    unsigned *out = (unsigned *)((char *)decoder + 0x18);
    decoder->unk04 += decoder->decode(decoder->unk04, out);
    decoder->FUN_0095E000();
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

// FUNCTION: 0x00960ED0
GFxFontDataCompactedSwf::GFxFontDataCompactedSwf() : Container(256), CompactedFont(Container), GlyphCount(0)
{
}

// FUNCTION: 0x00961010
GFxFontDataCompactedGfx::GFxFontDataCompactedGfx() : CompactedFont(Container)
{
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
