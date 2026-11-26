#ifndef INC_GFXFONTCOMPACTOR_H
#define INC_GFXFONTCOMPACTOR_H

#include "gfx/GContainers.h"
#include "gfx/GFxFont.h"
#include "gfx/GFxString.h"
#include "gfx/GRefCount.h"
#include "gfx/GTLTypes.h"

class GFxFontCompactor : public GRefCountBase<GFxFontCompactor>
{
public:
    struct VertexType
    {
        SInt16 x, y;
    };

    struct ContourType
    {
        UInt DataStart;
        UInt DataSize;
    };

    UInt8 pad10[0x10];
    GPodBVector<VertexType, 6> TmpVertices;   // +0x20
    GPodBVector<ContourType, 6> TmpContours;  // +0x34
    GPodBVector<VertexType, 6> TmpVertices2;  // +0x48

    void normalizeLastContour();                                // 0x009D9AC0
    void LineTo(SInt16 x, SInt16 y);                            // 0x009D9F10
    void QuadTo(SInt16 cx, SInt16 cy, SInt16 ax, SInt16 ay);    // 0x009D9FD0
};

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

template<class ContainerType>
class GFxCompactedFont
{
public:
    typedef ContainerType Container;

    char pad00[0x10];
    const ContainerType* pContainer; // +0x10 (at +0x48 of GFxFontDataCompactedSwf)
    UInt NumGlyphs;                  // +0x14 (at +0x4C)
    UInt GlyphTableOffset;           // +0x18 (at +0x50)

    UInt16 ReadUInt16(UInt pos) const
    {
        return UInt16((*pContainer)[pos]) | (UInt16((*pContainer)[pos + 1]) << 8);
    }

    UInt16 GetGlyphCode(UInt glyphIndex) const
    {
        return ReadUInt16(GlyphTableOffset + glyphIndex * 8);
    }
};

class GFxFontDataCompactedSwf : public GFxFont
{
public:
    virtual ~GFxFontDataCompactedSwf();
    virtual GFxTextureGlyphData* GetTextureGlyphData() const { return 0; }
    virtual int GetGlyphIndex(UInt16) const { return -1; }
    virtual bool IsHintedVectorGlyph(UInt, UInt) const { return false; }
    virtual bool IsHintedRasterGlyph(UInt, UInt) const { return false; }
    virtual GFxShapeCharacterDef* GetGlyphShape(UInt, UInt) { return 0; }
    virtual GFxGlyphRaster* GetGlyphRaster(UInt, UInt) { return 0; }
    virtual Float GetAdvance(UInt) const { return 0; }
    virtual Float GetKerningAdjustment(UInt, UInt) const { return 0; }
    virtual Float GetGlyphWidth(UInt) const { return 0; }
    virtual Float GetGlyphHeight(UInt) const { return 0; }
    virtual GRectF& GetGlyphBounds(UInt, GRectF* prect) const { return *prect; }
    virtual UInt GetGlyphShapeCount() const;
    virtual const char* GetName() const { return 0; }
    virtual bool HasVectorOrRasterGlyphs() const { return true; }
    virtual GFxString GetCharRanges() const;

    UInt pad20;
    GPodBVector<UByte, 12> Container;
    GFxCompactedFont<GPodBVector<UByte, 12> > CompactedFont;

    UInt16 GetGlyphCode(UInt glyphIndex) const
    {
        return CompactedFont.GetGlyphCode(glyphIndex);
    }
};

#endif
