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
    __forceinline WidthBounds ReadWidthBounds(UInt glyphIndex) const
    {
        WidthBounds bounds;
        GlyphReader reader(Decoder.Data);
        UInt pos = GlyphTableOffset + glyphIndex * 8;
        UInt start = Decoder.ReadUInt32fixlen(pos + 4);
        reader.ReadBounds(start);
        bounds.left = reader.x1;
        bounds.right = reader.x2;
        if (bounds.left >= bounds.right || reader.y1 >= reader.y2)
        {
            UInt low = pos + 2;
            UInt high = low + 1;
            bounds.left = 0;
            UInt16 width = UInt16((*Decoder.Data)[high] << 8);
            width |= (*Decoder.Data)[low];
            bounds.right = SInt16(width);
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
