#ifndef INC_GFXFONTCOMPACTOR_H
#define INC_GFXFONTCOMPACTOR_H

#include "gfx/GContainers.h"
#include "gfx/GFxFont.h"
#include "gfx/GFxPathDataStorage.h"
#include "gfx/GFxString.h"
#include "gfx/GRefCount.h"
#include "gfx/GTLTypes.h"
#include "GFxState.h"

class GFxLoadProcess;
struct GFxTagInfo;

class GFxFontCompactorParams : public GFxState
{
  public:
    UInt NominalSize;   // +0x14
    bool MergeContours; // +0x18
};

class GFxFontCompactor : public GRefCountBase<GFxFontCompactor>
{
  public:
    typedef GPodBVector<UByte, 12> ContainerType;

    struct VertexType
    {
        SInt16 x, y;
    };

    struct ContourType
    {
        UInt DataStart;
        UInt DataSize;
    };

    struct GlyphInfoType
    {
        UInt16 GlyphCode;
        UInt16 AdvanceX;
        UInt GlobalOffset;
    };

    struct KerningPairType
    {
        UInt16 Char1, Char2;
        SInt Adjustment;
    };

    struct ContourKeyType
    {
        const GFxFontCompactor *pCoord;
        UPInt HashValue;
        UInt DataStart;

        ContourKeyType() : pCoord(0), HashValue(0), DataStart(0)
        {
        }
        ContourKeyType(const GFxFontCompactor *p, UPInt hash, UInt start) : pCoord(p), HashValue(hash), DataStart(start)
        {
        }

        UPInt operator()(const ContourKeyType &data) const
        {
            return data.HashValue;
        }

        bool operator==(const ContourKeyType &cmpWith) const
        {
            return pCoord->contoursEqual(DataStart, cmpWith.pCoord, cmpWith.DataStart);
        }
    };

    struct GlyphKeyType
    {
        const GFxFontCompactor *pCoord;
        UPInt HashValue;
        UInt DataStart;

        GlyphKeyType() : pCoord(0), HashValue(0), DataStart(0)
        {
        }
        GlyphKeyType(const GFxFontCompactor *p, UPInt hash, UInt start) : pCoord(p), HashValue(hash), DataStart(start)
        {
        }

        UPInt operator()(const GlyphKeyType &data) const
        {
            return data.HashValue;
        }

        bool operator==(const GlyphKeyType &cmpWith) const
        {
            return pCoord->glyphsEqual(DataStart, cmpWith.pCoord, cmpWith.DataStart);
        }
    };

    typedef GTL::ghash_set<ContourKeyType, ContourKeyType> ContourHashType;
    typedef GTL::ghash_set<GlyphKeyType, GlyphKeyType> GlyphHashType;

    GFxPathDataEncoder<ContainerType> Encoder;    // +0x10
    GFxPathDataDecoder<ContainerType> Decoder;    // +0x14
    ContourHashType ContourHash;                  // +0x18
    GlyphHashType GlyphHash;                      // +0x1C
    GPodBVector<VertexType, 6> TmpVertices;       // +0x20
    GPodBVector<ContourType, 6> TmpContours;      // +0x34
    GPodBVector<VertexType, 6> TmpVertices2;      // +0x48
    GTL::ghash_set<UInt16> GlyphCodes;            // +0x5C
    GPodBVector<GlyphInfoType, 6> GlyphInfoTable; // +0x60
    GPodBVector<KerningPairType, 6> KerningTable; // +0x74
    UInt FontStartPos;                            // +0x88
    UInt FontNumGlyphs;                           // +0x8C
    UInt FontTotalGlyphBytes;                     // +0x90
    UInt FontMetricsPos;                          // +0x94

    GFxFontCompactor(ContainerType *container);                                                           // 0x009D8730
    ~GFxFontCompactor() throw();                                                                          // 0x009D87C0
    void StartFont(const char *name, UInt flags, UInt nominalSize, int ascent, int descent, int leading); // 0x009DA6E0
    void StartGlyph();                                                                                    // 0x009D7590
    void MoveTo(SInt16 x, SInt16 y);                                                                      // 0x009D9E80
    void AssignGlyphCode(UInt glyphIndex, UInt code);                                                     // 0x009DA110
    void SetFontMetrics(int ascent, int descent, int leading);                                            // 0x009D82D0
    void SetAdvance(UInt glyphIndex, SInt16 advance);                                                     // 0x009D78C0
    void AddKerningPair(UInt c1, UInt c2, int adjustment);                                                // 0x009DA170
    void EndFont();                                                                                       // 0x009DA220
    void computeBounds(int *x1, int *y1, int *x2, int *y2) const;                                         // 0x009D7140
    bool contoursEqual(UInt pos1, const GFxFontCompactor *p2,
                       UInt pos2) const;      // 0x009D76C0
    UInt navigateToEndGlyph(UInt pos) const;  // 0x009D75A0
    UPInt computeContourHash(UInt pos) const; // 0x009D7830
    UPInt computeGlyphHash(UInt pos) const;   // 0x009D81E0
    bool glyphsEqual(UInt pos1, const GFxFontCompactor *p2,
                     UInt pos2) const;                       // 0x009D8230
    void normalizeLastContour();                             // 0x009D9AC0
    void LineTo(SInt16 x, SInt16 y);                         // 0x009D9F10
    void QuadTo(SInt16 cx, SInt16 cy, SInt16 ax, SInt16 ay); // 0x009D9FD0
    void EndGlyph(bool mergeContours);                       // 0x009DA7E0
};

struct GFxCharRange
{
    UInt16 Start;
    UInt16 End;
    GFxCharRange()
    {
    }
    GFxCharRange(UInt16 s, UInt16 e) : Start(s), End(e)
    {
    }
};

struct GFxCharRangeLess
{
    bool operator()(const GFxCharRange &a, const GFxCharRange &b) const
    {
        return a.Start < b.Start;
    }
};

// The compacted font: the font header, glyph table and kerning table of a font
// stored in a byte container (GPodBVector<UByte, 12> for DefineFont2/3 tags
// compacted at load, GPodVector<UByte> for DefineCompactedFont tags). RTTI:
// GFxCompactedFont<C> : GRefCountBase<GFxCompactedFont<C> >, vftables
// 0x00B4CDCC (paged) and 0x00B4CDD8 (contiguous), one slot each: the shared
// deleting destructor 0x00960550 (frees Name, then ~GRefCountBaseImpl). 0x44
// bytes, held by value in GFxFontDataCompactedSwf (+0x38) and
// GFxFontDataCompactedGfx (+0x30), whose constructors (0x00960ED0, 0x00961010)
// inline the constructor below.
template <class ContainerType> class GFxCompactedFont : public GRefCountBase<GFxCompactedFont<ContainerType> >
{
  public:
    typedef ContainerType Container;

    struct GlyphReader
    {
        GFxPathDataDecoder<ContainerType> PathDecoder;
        UInt pos;
        SInt16 x1, y1, x2, y2;
        SInt x, y;
        UInt contours;
        UInt edges;
        UInt edgePos;
        bool inlineEdges;

        GlyphReader(const ContainerType *c) : PathDecoder(*c)
        {
        }
        void ReadEdge(SInt *edge);
        void NextContour();                   // 0x0095E000 (paged), 0x0095E110 (contiguous)
        void ReadBounds(UInt start);          // 0x0095F1A0 (paged), 0x0095F220 (contiguous)
        void GetBounds(GRectF *bounds) const; // 0x0095F310 (contiguous)
        void ReadGlyph(UInt start);           // 0x0095F370 (contiguous): bounds, contour count, first contour
    };

    GFxCompactedFont(const ContainerType &fontData) : Decoder(fontData)
    {
    }

    // Reads the font header at startPos (name, flags, nominal size, metrics,
    // glyph and kerning table positions); returns the bytes it spans, 0 when
    // the container is too short. 0x00961180 (paged), 0x009613D0 (contiguous).
    UInt AcquireFont(UInt startPos);

    const char *GetName() const
    {
        return &Name[0];
    }
    UInt GetFontFlags() const
    {
        return Flags;
    }
    UInt GetNumGlyphs() const
    {
        return NumGlyphs;
    }
    UInt GetNominalSize() const
    {
        return NominalSize;
    }
    Float GetAscent() const
    {
        return Ascent;
    }
    Float GetDescent() const
    {
        return Descent;
    }
    Float GetLeading() const
    {
        return Leading;
    }

    UInt16 ReadUInt16(UInt pos) const
    {
        return UInt16((*Decoder.Data)[pos]) | (UInt16((*Decoder.Data)[pos + 1]) << 8);
    }

    UInt16 GetGlyphCode(UInt glyphIndex) const
    {
        return ReadUInt16(GlyphTableOffset + glyphIndex * 8);
    }

    SInt GetGlyphIndex(UInt16 code) const;   // 0x0095EC40 (paged), 0x0095EE90 (contiguous)
    Float GetAdvance(UInt glyphIndex) const; // 0x0095ECE0 (paged)
    Float GetKerningAdjustment(UInt lastCode, UInt thisCode) const;

    void AcquirePath(UInt glyphIndex, GlyphReader *reader) const;
    void GetGlyphBounds(UInt glyphIndex, GRectF *prect) const; // 0x00960960 (paged)
    Float GetGlyphWidth(UInt glyphIndex) const;                // 0x009606C0 (paged), 0x009607E0 (contiguous)
    Float GetGlyphHeight(UInt glyphIndex) const;               // 0x00960770 (paged), 0x00960880 (contiguous)

    // The horizontal extent of a glyph: its bounds, or [0, advance] for an empty glyph.
    struct WidthBounds
    {
        SInt16 left, right;
    };
    GINLINE WidthBounds ReadWidthBounds(UInt glyphIndex) const
    {
        WidthBounds bounds;
        GlyphReader reader(Decoder.Data);
        UInt pos = GlyphTableOffset + glyphIndex * 8;
        reader.ReadBounds(Decoder.ReadUInt32fixlen(pos + 4));
        if (reader.x1 >= reader.x2 || reader.y1 >= reader.y2)
        {
            bounds.left = 0;
            bounds.right = SInt16(Decoder.ReadSInt16fixlen(pos + 2));
        }
        else
        {
            bounds.left = reader.x1;
            bounds.right = reader.x2;
        }
        return bounds;
    }

    GFxPathDataDecoder<ContainerType> Decoder; // +0x10: the font's byte container
    UInt NumGlyphs;                            // +0x14 (at +0x4C / +0x44 of the Swf / Gfx font)
    UInt GlyphTableOffset;                     // +0x18
    UInt NumKerningPairs;                      // +0x1C
    UInt KerningTablePos;                      // +0x20
    GPodVector<char> Name;                     // +0x24, its array at +0x2C (GetName slots 0x0090AA60 / 0x00874E40)
    UInt Flags;                                // +0x30
    UInt NominalSize;                          // +0x34 (at +0x6C / +0x64)
    Float Ascent;                              // +0x38
    Float Descent;                             // +0x3C
    Float Leading;                             // +0x40
};

template <class ContainerType> inline Float GFxCompactedFont<ContainerType>::GetAdvance(UInt glyphIndex) const
{
    UInt pos = GlyphTableOffset + glyphIndex * 8 + 2;
    return Float(UInt(Decoder.ReadSInt16fixlen(pos)));
}

template <class ContainerType> void GFxCompactedFont<ContainerType>::GlyphReader::NextContour()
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

template <class ContainerType> SInt GFxCompactedFont<ContainerType>::GetGlyphIndex(UInt16 code) const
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

template <class ContainerType>
Float GFxCompactedFont<ContainerType>::GetKerningAdjustment(UInt lastCode, UInt thisCode) const
{
    int end = int(NumKerningPairs) - 1;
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

template <class ContainerType> void GFxCompactedFont<ContainerType>::GlyphReader::ReadBounds(UInt start)
{
    SInt value;
    pos = start;
    pos += PathDecoder.ReadSInt15(pos, &value);
    x1 = SInt16(value);
    pos += PathDecoder.ReadSInt15(pos, &value);
    y1 = SInt16(value);
    pos += PathDecoder.ReadSInt15(pos, &value);
    x2 = SInt16(value);
    pos += PathDecoder.ReadSInt15(pos, &value);
    y2 = SInt16(value);
}

template <class ContainerType> void GFxCompactedFont<ContainerType>::GlyphReader::GetBounds(GRectF *bounds) const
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

template <class ContainerType> inline void GFxCompactedFont<ContainerType>::GlyphReader::ReadGlyph(UInt start)
{
    ReadBounds(start);
    pos += PathDecoder.ReadUInt15(pos, &contours);
    NextContour();
}

template <class ContainerType> Float GFxCompactedFont<ContainerType>::GetGlyphWidth(UInt glyphIndex) const
{
    WidthBounds bounds = ReadWidthBounds(glyphIndex);
    return Float(bounds.right - bounds.left);
}

template <class ContainerType> Float GFxCompactedFont<ContainerType>::GetGlyphHeight(UInt glyphIndex) const
{
    GlyphReader reader(Decoder.Data);
    reader.ReadBounds(Decoder.ReadUInt32fixlen(GlyphTableOffset + glyphIndex * 8 + 4));
    if (reader.x1 >= reader.x2 || reader.y1 >= reader.y2)
        reader.y1 = reader.y2 = 0;
    return Float(SInt(reader.y2) - SInt(reader.y1));
}

template <class ContainerType>
void GFxCompactedFont<ContainerType>::GetGlyphBounds(UInt glyphIndex, GRectF *prect) const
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

template <class ContainerType>
void GFxCompactedFont<ContainerType>::AcquirePath(UInt glyphIndex, GlyphReader *reader) const
{
    reader->ReadGlyph(Decoder.ReadUInt32fixlen(GlyphTableOffset + glyphIndex * 8 + 4));
}

template <class ContainerType> void GFxCompactedFont<ContainerType>::GlyphReader::ReadEdge(SInt *edge)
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

template <class ContainerType> UInt GFxCompactedFont<ContainerType>::AcquireFont(UInt startPos)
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

// GFxFont over a DefineFont2/3 tag compacted at load time. 0x80 bytes,
// vftable 0x00B4CDE4 (17 slots), constructor 0x00960ED0, destructor 0x00960060.
class GFxFontDataCompactedSwf : public GFxFont
{
  public:
    typedef GPodBVector<UByte, 12> ContainerType;

    GFxFontDataCompactedSwf();          // 0x00960ED0
    virtual ~GFxFontDataCompactedSwf(); // 0x00960060

    virtual GFxTextureGlyphData *GetTextureGlyphData() const;                 // 0x009601A0
    virtual void SetTextureGlyphData(GFxTextureGlyphData *ptextureGlyphData); // 0x00985E50
    virtual int GetGlyphIndex(UInt16 code);                                   // 0x009600B0
    virtual bool IsHintedVectorGlyph(UInt, UInt) const
    {
        return false;
    }
    virtual bool IsHintedRasterGlyph(UInt, UInt) const
    {
        return false;
    }
    virtual GFxShapeBase *GetGlyphShape(UInt glyphIndex, UInt glyphSize); // 0x00964B90
    virtual GFxGlyphRaster *GetGlyphRaster(UInt, UInt)
    {
        return 0;
    }
    virtual Float GetAdvance(UInt glyphIndex) const;                        // 0x009600C0
    virtual Float GetKerningAdjustment(UInt lastCode, UInt thisCode) const; // 0x00960110
    virtual Float GetGlyphWidth(UInt glyphIndex) const;                     // 0x00960F70
    virtual Float GetGlyphHeight(UInt glyphIndex) const;                    // 0x00960FC0
    virtual GRectF &GetGlyphBounds(UInt glyphIndex, GRectF *prect) const;   // 0x009619F0
    virtual UInt GetGlyphShapeCount() const;                                // 0x0042F950
    virtual const char *GetName() const;                                    // 0x0090AA60
    virtual bool HasVectorOrRasterGlyphs() const;                           // 0x0095DD90
    virtual GFxString GetCharRanges() const;                                // 0x009635C0

    void Read(GFxLoadProcess *load, const GFxTagInfo &tag); // 0x009629C0

    UInt16 GetGlyphCode(UInt glyphIndex) const
    {
        return CompactedFont.GetGlyphCode(glyphIndex);
    }

    GPtr<GFxTextureGlyphData> pTGData;                       // +0x20
    ContainerType Container;                                 // +0x24 (0x14)
    GFxCompactedFont<GPodBVector<UByte, 12> > CompactedFont; // +0x38 (0x44)
    UInt GlyphCount;                                         // +0x7C
};

// GFxFont over a DefineCompactedFont tag. 0x74 bytes, vftable 0x00B4CE2C (17
// slots), constructor 0x00961010, destructor 0x00960150.
class GFxFontDataCompactedGfx : public GFxFont
{
  public:
    typedef GPodVector<UByte> ContainerType;

    GFxFontDataCompactedGfx();          // 0x00961010
    virtual ~GFxFontDataCompactedGfx(); // 0x00960150

    virtual GFxTextureGlyphData *GetTextureGlyphData() const;                 // 0x009601A0
    virtual void SetTextureGlyphData(GFxTextureGlyphData *ptextureGlyphData); // 0x00985E50
    virtual int GetGlyphIndex(UInt16 code);                                   // 0x009601B0
    virtual bool IsHintedVectorGlyph(UInt, UInt) const
    {
        return false;
    }
    virtual bool IsHintedRasterGlyph(UInt, UInt) const
    {
        return false;
    }
    virtual GFxShapeBase *GetGlyphShape(UInt glyphIndex, UInt glyphSize); // 0x00964BA0
    virtual GFxGlyphRaster *GetGlyphRaster(UInt, UInt)
    {
        return 0;
    }
    virtual Float GetAdvance(UInt glyphIndex) const;                        // 0x009601C0
    virtual Float GetKerningAdjustment(UInt lastCode, UInt thisCode) const; // 0x00960230
    virtual Float GetGlyphWidth(UInt glyphIndex) const;                     // 0x009610A0
    virtual Float GetGlyphHeight(UInt glyphIndex) const;                    // 0x009610F0
    virtual GRectF &GetGlyphBounds(UInt glyphIndex, GRectF *prect) const;   // 0x00961B70
    virtual UInt GetGlyphShapeCount() const;                                // 0x00424040
    virtual const char *GetName() const;                                    // 0x00874E40
    virtual bool HasVectorOrRasterGlyphs() const;                           // 0x0095E7C0
    virtual GFxString GetCharRanges() const;                                // 0x009635E0

    // Reads the DefineCompactedFont tag's bytes into Container and the font
    // header from them. 0x00961A10
    void Read(GFxLoadProcess *load, const GFxTagInfo &tag);

    UInt16 GetGlyphCode(UInt glyphIndex) const
    {
        return CompactedFont.GetGlyphCode(glyphIndex);
    }

    GPtr<GFxTextureGlyphData> pTGData;                  // +0x20
    ContainerType Container;                            // +0x24 (0x0C)
    GFxCompactedFont<GPodVector<UByte> > CompactedFont; // +0x30 (0x44)
};

#endif
