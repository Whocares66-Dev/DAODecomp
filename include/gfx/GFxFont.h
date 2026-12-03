#ifndef INC_GFxFont_H
#define INC_GFxFont_H

#include "GTypes.h"
#include "GRefCount.h"
#include "GTypes2DF.h"
#include "GFxString.h"

class GFxTextureGlyphData;
class GFxShapeBase;
class GFxFontProvider;

class GFxGlyphRaster : public GRefCountBase<GFxGlyphRaster>
{
  public:
    GFxGlyphRaster() : Width(0), Height(0), OriginX(0), OriginY(0)
    {
    }

    GTL::garray<UByte> Raster;
    UInt Width, Height;
    SInt OriginX, OriginY;
};

class GFxFont : public GRefCountBase<GFxFont>
{
  public:
    GFxFont(UInt fontFlagsArg = 0) : Ascent(0), Descent(0), Leading(0), Flags(fontFlagsArg)
    {
        SetRefCountMode(GFC_REFCOUNT_THREADSAFE);
    }
    virtual ~GFxFont()
    {
    }

    enum FontFlags
    {

        FF_Italic = 0x0001,
        FF_Bold = 0x0002,
        FF_BoldItalic = FF_Bold | FF_Italic,

        FF_Style_Mask = FF_BoldItalic,

        FF_DeviceFont = 0x0010,

        FF_NativeHinting = 0x0020,
        FF_NotResolved = 0x0040,

        FF_CodePage_Mask = 0x0300,
        FF_CodePage_Unicode = 0x0000,
        FF_CodePage_Ansi = 0x0100,
        FF_CodePage_ShiftJis = 0x0200,

        FF_CreateFont_Mask = FF_Style_Mask | FF_CodePage_Mask,

        FF_GlyphShapesStripped = 0x1000,
        FF_HasLayout = 0x2000,
        FF_WideCodes = 0x8000
    };

    enum NativeHintingRange
    {
        DontHint,
        HintCJK,
        HintAll
    };

    struct NativeHintingType
    {
        GFxString Typeface;
        NativeHintingRange RasterRange;
        NativeHintingRange VectorRange;
        UInt MaxRasterHintedSize;
        UInt MaxVectorHintedSize;
    };

    virtual GFxTextureGlyphData *GetTextureGlyphData() const = 0;
    virtual void SetTextureGlyphData(GFxTextureGlyphData *)
    {
    }
    virtual int GetGlyphIndex(UInt16 code) = 0;
    virtual bool IsHintedVectorGlyph(UInt glyphIndex, UInt glyphSize) const = 0;
    virtual bool IsHintedRasterGlyph(UInt glyphIndex, UInt glyphSize) const = 0;
    virtual GFxShapeBase *GetGlyphShape(UInt glyphIndex, UInt glyphSize) = 0;
    virtual GFxGlyphRaster *GetGlyphRaster(UInt glyphIndex, UInt glyphSize) = 0;
    virtual Float GetAdvance(UInt glyphIndex) const = 0;
    virtual Float GetKerningAdjustment(UInt lastCode, UInt thisCode) const = 0;
    virtual Float GetGlyphWidth(UInt glyphIndex) const = 0;
    virtual Float GetGlyphHeight(UInt glyphIndex) const = 0;
    virtual GRectF &GetGlyphBounds(UInt glyphIndex, GRectF *prect) const = 0;

    virtual UInt GetGlyphShapeCount() const
    {
        return 0;
    }

    inline Float GetLeading() const
    {
        return Leading;
    }
    inline Float GetDescent() const
    {
        return Descent;
    }
    inline Float GetAscent() const
    {
        return Ascent;
    }

    virtual const char *GetName() const = 0;
    inline UInt GetFontFlags() const
    {
        return Flags;
    }
    inline UInt GetFontStyleFlags() const
    {
        return Flags & FF_Style_Mask;
    }
    inline UInt GetCreateFontFlags() const
    {
        return Flags & FF_CreateFont_Mask;
    }

    inline bool IsItalic() const
    {
        return (Flags & FF_Italic) != 0;
    }
    inline bool IsBold() const
    {
        return (Flags & FF_Bold) != 0;
    }
    inline bool IsDeviceFont() const
    {
        return (Flags & FF_DeviceFont) != 0;
    }
    inline bool HasNativeHinting() const
    {
        return (Flags & FF_NativeHinting) != 0;
    }

    inline FontFlags GetCodePage() const
    {
        return (FontFlags)(Flags & FF_CodePage_Mask);
    }
    inline bool AreUnicodeChars() const
    {
        return GetCodePage() == FF_CodePage_Unicode;
    }
    inline bool GlyphShapesStripped() const
    {
        return (Flags & FF_GlyphShapesStripped) != 0;
    }
    inline bool HasLayout() const
    {
        return (Flags & FF_HasLayout) != 0;
    }
    inline bool AreWideCodes() const
    {
        return (Flags & FF_WideCodes) != 0;
    }

    static bool MatchFontFlags_Static(UInt fontFlagsArg, UInt matchFlagsArg)
    {
        UInt matchMaskVar =
            (matchFlagsArg & FF_DeviceFont) | ((matchFlagsArg & FF_CodePage_Mask) ? FF_CodePage_Mask : 0);
        UInt ourFlagsVar = fontFlagsArg & (FF_Style_Mask | matchMaskVar);
        UInt flagsVar = matchFlagsArg & (FF_Style_Mask | FF_DeviceFont | FF_CodePage_Mask);
        return (ourFlagsVar == flagsVar);
    }

    static bool IsCJK(UInt16 code);

    bool MatchFontFlags(UInt matchFlagsArg) const
    {
        return MatchFontFlags_Static(GetFontFlags(), matchFlagsArg);
    }

    bool MatchSubstituteFont(GFxFont *fdArg) const
    {
        return MatchFont(fdArg->GetName(), fdArg->GetCreateFontFlags());
    }
    bool MatchFont(const char *nameArg, UInt matchFlagsArg) const
    {
        return (MatchFontFlags(matchFlagsArg) && !GFxString::CompareNoCase(GetName(), nameArg));
    }

    virtual bool HasVectorOrRasterGlyphs() const
    {
        return true;
    }
    virtual GFxString GetCharRanges() const
    {
        return GFxString("");
    }

    void SetNotResolvedFlag()
    {
        Flags |= FF_NotResolved;
    }

  protected:
    void SetFontMetrics(Float leadingArg, Float ascentArg, Float descentArg)
    {
        Leading = leadingArg;
        Ascent = ascentArg;
        Descent = descentArg;
    }

    void SetItalic(bool vArg = true)
    {
        (vArg) ? Flags |= FF_Italic : Flags &= ~FF_Italic;
    }
    void SetBold(bool vArg = true)
    {
        (vArg) ? Flags |= FF_Bold : Flags &= ~FF_Bold;
    }
    void SetCodePage(FontFlags codePageArg)
    {
        Flags = (Flags & ~FF_CodePage_Mask) | (codePageArg & FF_CodePage_Mask);
    }
    void SetGlyphShapesStripped()
    {
        Flags |= FF_GlyphShapesStripped;
    }
    void SetHasLayout(bool vArg = true)
    {
        (vArg) ? Flags |= FF_HasLayout : Flags &= ~FF_HasLayout;
    }
    void SetWideCodes(bool vArg = true)
    {
        (vArg) ? Flags |= FF_WideCodes : Flags &= ~FF_WideCodes;
    }

    static inline Float GetDefaultGlyphWidth()
    {
        return 512.0f;
    }
    static inline Float GetDefaultGlyphHeight()
    {
        return 1024.0f;
    }

    Float Ascent;
    Float Descent;
    Float Leading;
    UInt Flags;
};

#endif
