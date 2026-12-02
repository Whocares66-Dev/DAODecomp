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
    ~GFxFontCompactor();                                                                                  // 0x009D87C0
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

template <class ContainerType> class GFxCompactedFont
{
  public:
    typedef ContainerType Container;

    char pad00[0x10];
    union {
        const ContainerType *pContainer;           // +0x10 (at +0x48 of GFxFontDataCompactedSwf, +0x40 of
                                                   // GFxFontDataCompactedGfx)
        GFxPathDataDecoder<ContainerType> Decoder; // +0x10: the same word; the kerning search reads through the
                                                   // decoder (0x0095EEF0)
    };
    UInt NumGlyphs;        // +0x14 (at +0x4C / +0x44)
    UInt GlyphTableOffset; // +0x18 (at +0x50 / +0x48)
    UInt NumKerningPairs;  // +0x1C
    UInt KerningTablePos;  // +0x20
    char pad24[0x10];
    UInt NominalSize; // +0x34 (at +0x6C / +0x64)
    char pad38[0x0C];

    UInt GetNumGlyphs() const
    {
        return NumGlyphs;
    }
    UInt GetNominalSize() const
    {
        return NominalSize;
    }

    UInt16 ReadUInt16(UInt pos) const
    {
        return UInt16((*pContainer)[pos]) | (UInt16((*pContainer)[pos + 1]) << 8);
    }

    UInt16 GetGlyphCode(UInt glyphIndex) const
    {
        return ReadUInt16(GlyphTableOffset + glyphIndex * 8);
    }

    UInt FUN_00961180(UInt pos);             // 0x00961180
    SInt GetGlyphIndex(UInt16 code) const;   // 0x0095EE90 (contiguous)
    Float GetAdvance(UInt glyphIndex) const; // 0x0095ECE0 (paged)
    Float GetKerningAdjustment(UInt lastCode, UInt thisCode) const;

    struct GlyphReader
    {
        union {
            const ContainerType *pContainer;
            GFxPathDataDecoder<ContainerType> PathDecoder;
        };
        UInt pos;
        SInt16 x1, y1, x2, y2;
        SInt x, y;
        UInt contours;
        UInt edges;
        UInt edgePos;
        bool inlineEdges;

        GlyphReader(const ContainerType *c);
        void ReadEdge(SInt *edge);
        void NextContour();                   // 0x0095E000 (paged), 0x0095E110 (contiguous)
        void ReadBounds(UInt start);          // 0x0095F1A0 (paged), 0x0095F220 (contiguous)
        void GetBounds(GRectF *bounds) const; // 0x0095F310 (contiguous)
    };

    void AcquirePath(UInt glyphIndex, GlyphReader *reader) const;
    void GetGlyphBounds(UInt glyphIndex, GRectF *prect) const; // 0x00960960 (paged)
};

class GFxFontDataCompactedSwf : public GFxFont
{
  public:
    virtual ~GFxFontDataCompactedSwf();
    virtual GFxTextureGlyphData *GetTextureGlyphData() const
    {
        return 0;
    }
    virtual int GetGlyphIndex(UInt16) const
    {
        return -1;
    }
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
    virtual Float GetAdvance(UInt) const
    {
        return 0;
    }
    virtual Float GetKerningAdjustment(UInt, UInt) const
    {
        return 0;
    }
    virtual Float GetGlyphWidth(UInt) const
    {
        return 0;
    }
    virtual Float GetGlyphHeight(UInt) const
    {
        return 0;
    }
    virtual GRectF &GetGlyphBounds(UInt, GRectF *prect) const
    {
        return *prect;
    }
    virtual UInt GetGlyphShapeCount() const;
    virtual const char *GetName() const
    {
        return 0;
    }
    virtual bool HasVectorOrRasterGlyphs() const
    {
        return true;
    }
    virtual GFxString GetCharRanges() const;

    UInt pad20;
    GPodBVector<UByte, 12> Container;
    GFxCompactedFont<GPodBVector<UByte, 12> > CompactedFont;
    UInt GlyphCount;                                        // +0x7C
    void Read(GFxLoadProcess *load, const GFxTagInfo &tag); // 0x009629C0

    UInt16 GetGlyphCode(UInt glyphIndex) const
    {
        return CompactedFont.GetGlyphCode(glyphIndex);
    }
};

class GFxFontDataCompactedGfx : public GFxFont
{
  public:
    virtual ~GFxFontDataCompactedGfx();
    virtual GFxTextureGlyphData *GetTextureGlyphData() const
    {
        return 0;
    }
    virtual int GetGlyphIndex(UInt16)
    {
        return -1;
    }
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
    virtual Float GetAdvance(UInt) const
    {
        return 0;
    }
    virtual Float GetKerningAdjustment(UInt, UInt) const
    {
        return 0;
    }
    virtual Float GetGlyphWidth(UInt) const
    {
        return 0;
    }
    virtual Float GetGlyphHeight(UInt) const
    {
        return 0;
    }
    virtual GRectF &GetGlyphBounds(UInt, GRectF *prect) const
    {
        return *prect;
    }
    virtual UInt GetGlyphShapeCount() const;
    virtual const char *GetName() const
    {
        return 0;
    }
    virtual bool HasVectorOrRasterGlyphs() const
    {
        return true;
    }
    virtual GFxString GetCharRanges() const; // 0x009635E0

    UInt pad20;
    GPodVector<UByte> Container;
    GFxCompactedFont<GPodVector<UByte> > CompactedFont;

    UInt16 GetGlyphCode(UInt glyphIndex) const
    {
        return CompactedFont.GetGlyphCode(glyphIndex);
    }
};

#endif
