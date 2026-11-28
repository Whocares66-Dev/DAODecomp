#ifndef INC_GFxFontResource_H
#define INC_GFxFontResource_H

#include "GTLTypes.h"
#include "GRenderer.h"

#include "GImageInfo.h"

#include "GFxPlayer.h"
#include "GFxLoader.h"

#include "GFxResourceHandle.h"
#include "GFxImageResource.h"

#include "GFxTags.h"

#include "GFxFont.h"

class GFxFontResource;
class GFxFontData;
class GFxTextureGlyph;
class GFxTextureGlyphData;

class GFile;
class GFxMovieSub;
class GFxMovieDataDef;
class GFxShapeCharacterDef;
class GFxStream;

class GFxLoadProcess;

#ifndef GFX_FONT_CACHE_TEXTURE_SIZE_MINIMUM
#define GFX_FONT_CACHE_TEXTURE_SIZE_MINIMUM 32
#endif

class GFxTextureGlyph : public GRefCountBase<GFxTextureGlyph>
{
  public:
    GFxResourcePtr<GFxImageResource> pImage;
    GRenderer::Rect UvBounds;
    GRenderer::Point UvOrigin;

    GFxTextureGlyph()
    {
    }
    ~GFxTextureGlyph()
    {
    }
    GFxTextureGlyph(const GFxTextureGlyph &srcArg) : GRefCountBase<GFxTextureGlyph>()
    {
        pImage = srcArg.pImage;
        UvBounds = srcArg.UvBounds;
        UvOrigin = srcArg.UvOrigin;
    }
    const GFxTextureGlyph &operator=(const GFxTextureGlyph &srcArg)
    {
        pImage = srcArg.pImage;
        UvBounds = srcArg.UvBounds;
        UvOrigin = srcArg.UvOrigin;
        return *this;
    }

    void SetImageResource(GFxImageResource *resArg)
    {
        pImage = resArg;
    }
    void SetImageResource(const GFxResourceHandle &rhArg)
    {
        pImage.SetFromHandle(rhArg);
    }

    bool HasImageResource() const
    {
        return !pImage.IsNull();
    }

    GImageInfoBase *GetImageInfo(const GFxResourceBinding *pbinding) const;
};

class GFxTextureGlyphData : public GRefCountBase<GFxTextureGlyphData>
{
  public:
    typedef GFxFontPackParams::TextureConfig TextureConfig;

  private:
    TextureConfig PackTextureConfig;

    typedef GTL::ghash<GFxResourceId, GFxResourcePtr<GFxImageResource> > ImageResourceHash;

    GTL::garray<GFxTextureGlyph> TextureGlyphs;

    ImageResourceHash GlyphsTextures;

    bool FileCreation;

  public:
    GFxTextureGlyphData(UInt glyphCountArg = 0, bool isLoadedFromFileArg = false)
    {
        FileCreation = isLoadedFromFileArg;
        TextureGlyphs.resize(glyphCountArg);
    }

    void GetTextureConfig(TextureConfig *configArg) const
    {
        *configArg = PackTextureConfig;
    }
    void SetTextureConfig(const TextureConfig &configArg)
    {
        PackTextureConfig = configArg;
    }

    Float GetTextureGlyphScale() const;

    bool IsLoadedFromFile() const
    {
        return FileCreation;
    }

    UInt GetTextureGlyphCount() const
    {
        return (UInt)TextureGlyphs.size();
    }
    const GFxTextureGlyph &GetTextureGlyph(UInt glyphIndex) const;

    void WipeTextureGlyphs();
    void AddTextureGlyph(UInt glyphIndex, const GFxTextureGlyph &glyph);

    void AddTexture(GFxResourceId textureId, GFxImageResource *pimageRes);
    void AddTexture(GFxResourceId textureId, const GFxResourceHandle &rh);

    UInt GetConfigTextureWidth() const
    {
        return PackTextureConfig.TextureWidth;
    }
    UInt GetConfigTextureHeight() const
    {
        return PackTextureConfig.TextureHeight;
    }

    struct TextureGlyphVisitor
    {
        virtual ~TextureGlyphVisitor()
        {
        }
        virtual void Visit(UInt index, GFxTextureGlyph *ptextureGlyph) = 0;
    };
    void VisitTextureGlyphs(TextureGlyphVisitor *);

    struct TexturesVisitor
    {
        virtual ~TexturesVisitor()
        {
        }
        virtual void Visit(GFxResourceId textureId, GFxImageResource *pimageRes) = 0;
    };
    void VisitTextures(TexturesVisitor *, GFxResourceBinding *pbinding);
};

class GFxFontData : public GFxFont
{
  public:
    GFxFontData();
    GFxFontData(const char *name, UInt fontFlags);
    ~GFxFontData();

    void Read(GFxLoadProcess *p, const GFxTagInfo &tagInfo);
    void ReadFontInfo(GFxStream *in, GFxTagType tagType);

    bool MatchSubstituteFont(GFxFontData *fdArg) const
    {
        return MatchFont(fdArg->GetName(), fdArg->GetCreateFontFlags());
    }

    GFxTextureGlyphData *GetTextureGlyphData() const
    {
        return pTextureGlyphData;
    }
    int GetGlyphIndex(UInt16 code);
    bool IsHintedVectorGlyph(UInt, UInt) const
    {
        return false;
    }
    bool IsHintedRasterGlyph(UInt, UInt) const
    {
        return false;
    }
    GFxShapeCharacterDef *GetGlyphShape(UInt glyphIndex, UInt glyphSize);
    GFxGlyphRaster *GetGlyphRaster(UInt, UInt)
    {
        return 0;
    }
    Float GetAdvance(UInt glyphIndex) const;
    Float GetKerningAdjustment(UInt lastCode, UInt thisCode) const;

    UInt GetGlyphShapeCount() const
    {
        return (UInt)Glyphs.size();
    }

    Float GetGlyphWidth(UInt glyphIndex) const;
    Float GetGlyphHeight(UInt glyphIndex) const;
    GRectF &GetGlyphBounds(UInt glyphIndex, GRectF *prect) const;

    virtual const char *GetName() const
    {
        return Name;
    }

    inline bool HasVectorOrRasterGlyphs() const
    {
        return CodeTable.size() != 0;
    }
    virtual GFxString GetCharRanges() const;

    void SetTextureGlyphData(GFxTextureGlyphData *dataArg)
    {
        GASSERT(dataArg->IsLoadedFromFile());
        pTextureGlyphData = dataArg;
    }

    GFxResourceData CreateFontResourceData();

  private:
    void ReadCodeTable(GFxStream *in);

    char *Name;

    GPtr<GFxTextureGlyphData> pTextureGlyphData;

    GTL::garray<GPtr<GFxShapeCharacterDef> > Glyphs;

    GTL::ghash_identity<UInt16, UInt16> CodeTable;

    struct AdvanceEntry
    {
        Float Advance;
        SInt16 Left;
        SInt16 Top;
        UInt16 Width;
        UInt16 Height;
    };
    GTL::garray<AdvanceEntry> AdvanceTable;

    struct KerningPair
    {
        UInt16 Char0, Char1;
        bool operator==(const KerningPair &kArg) const
        {
            return Char0 == kArg.Char0 && Char1 == kArg.Char1;
        }
    };
    GTL::ghash<KerningPair, Float> KerningPairs;
};

class GFxFontResource : public GFxResource
{
  public:
    GFxFontResource(GFxFont *pfont, GFxResourceBinding *pbinding);

    GFxFontResource(GFxFont *pfont, const GFxResourceKey &key);
    ~GFxFontResource();

    typedef GFxFont::FontFlags FontFlags;

    GFxFont *GetFont() const
    {
        return pFont;
    }
    GFxResourceBinding *GetBinding() const
    {
        return pBinding;
    }

    class DisposeHandler
    {
      public:
        virtual ~DisposeHandler()
        {
        }
        virtual void OnDispose(GFxFontResource *) = 0;
    };

    void AddDisposeHandler(DisposeHandler *h);
    void RemoveDisposeHandler(DisposeHandler *h);

    bool MatchFont(const char *nameArg, UInt matchFlagsArg) const
    {
        return pFont->MatchFont(nameArg, matchFlagsArg);
    }
    bool MatchFontFlags(UInt matchFlagsArg) const
    {
        return pFont->MatchFontFlags(matchFlagsArg);
    }

    inline const char *GetName() const
    {
        return pFont->GetName();
    }
    inline UInt GetGlyphShapeCount() const
    {
        return pFont->GetGlyphShapeCount();
    }

    GFxTextureGlyphData *GetTextureGlyphData() const
    {
        return pTGData.GetPtr();
    }
    GFxShapeCharacterDef *GetGlyphShape(UInt glyphIndexArg, UInt glyphSizeArg) const
    {
        return pFont->GetGlyphShape(glyphIndexArg, glyphSizeArg);
    }
    GFxGlyphRaster *GetGlyphRaster(UInt glyphIndexArg, UInt glyphSizeArg) const
    {
        return pFont->GetGlyphRaster(glyphIndexArg, glyphSizeArg);
    }

    int GetGlyphIndex(UInt16 codeArg) const
    {
        return pFont->GetGlyphIndex(codeArg);
    }
    bool IsHintedVectorGlyph(UInt glyphIndexArg, UInt glyphSizeArg) const
    {
        return pFont->IsHintedVectorGlyph(glyphIndexArg, glyphSizeArg);
    }
    bool IsHintedRasterGlyph(UInt glyphIndexArg, UInt glyphSizeArg) const
    {
        return pFont->IsHintedRasterGlyph(glyphIndexArg, glyphSizeArg);
    }
    Float GetAdvance(UInt glyphIndexArg) const
    {
        return pFont->GetAdvance(glyphIndexArg);
    }
    Float GetKerningAdjustment(UInt lastCodeArg, UInt thisCodeArg) const
    {
        return pFont->GetKerningAdjustment(lastCodeArg, thisCodeArg);
    }
    Float GetGlyphWidth(UInt glyphIndexArg) const
    {
        return pFont->GetGlyphWidth(glyphIndexArg);
    }
    Float GetGlyphHeight(UInt glyphIndexArg) const
    {
        return pFont->GetGlyphHeight(glyphIndexArg);
    }
    GRectF &GetGlyphBounds(UInt glyphIndexArg, GRectF *rectArg) const
    {
        return pFont->GetGlyphBounds(glyphIndexArg, rectArg);
    }
    Float GetLeading() const
    {
        return pFont->GetLeading();
    }
    Float GetDescent() const
    {
        return pFont->GetDescent();
    }
    Float GetAscent() const
    {
        return pFont->GetAscent();
    }

    inline UInt GetFontFlags() const
    {
        return pFont->GetFontFlags();
    }
    inline UInt GetFontStyleFlags() const
    {
        return pFont->GetFontStyleFlags();
    }
    inline UInt GetCreateFontFlags() const
    {
        return pFont->GetCreateFontFlags();
    }
    inline bool IsItalic() const
    {
        return pFont->IsItalic();
    }
    inline bool IsBold() const
    {
        return pFont->IsBold();
    }
    inline bool IsDeviceFont() const
    {
        return pFont->IsDeviceFont();
    }
    inline bool HasNativeHinting() const
    {
        return pFont->HasNativeHinting();
    }

    inline bool AreUnicodeChars() const
    {
        return pFont->AreUnicodeChars();
    }
    inline FontFlags GetCodePage() const
    {
        return pFont->GetCodePage();
    }
    inline bool GlyphShapesStripped() const
    {
        return pFont->GlyphShapesStripped();
    }
    inline bool HasLayout() const
    {
        return pFont->HasLayout();
    }
    inline bool AreWideCodes() const
    {
        return pFont->AreWideCodes();
    }

    inline UInt16 GetLowerCaseTop(GFxLog *logArg)
    {
        if (LowerCaseTop == 0)
            calcLowerUpperTop(logArg);
        return (LowerCaseTop <= 0) ? 0 : LowerCaseTop;
    }
    inline UInt16 GetUpperCaseTop(GFxLog *logArg)
    {
        if (UpperCaseTop == 0)
            calcLowerUpperTop(logArg);
        return (UpperCaseTop <= 0) ? 0 : UpperCaseTop;
    }

    typedef GFxFontPackParams::TextureConfig TextureConfig;

    inline void GetTextureConfig(TextureConfig *configArg) const
    {
        if (pTGData)
            pTGData->GetTextureConfig(configArg);
    }

    void SetTextureGlyphData(GFxTextureGlyphData *dataArg)
    {
        pTGData = dataArg;
    }

    virtual UInt GetResourceTypeCode() const
    {
        return MakeTypeCode(RT_Font);
    }
    virtual GFxResourceKey GetKey()
    {
        return FontKey;
    }

    static GFxFontResource *CreateFontResource(const char *pname, UInt fontFlags, GFxFontProvider *pprovider,
                                               GFxResourceWeakLib *plib);

    static GFxResourceKey CreateFontResourceKey(const char *pname, UInt fontFlags, GFxFontProvider *pfontProvider);

  private:
    UInt16 calcTopBound(UInt16 code);
    void calcLowerUpperTop(GFxLog *log);

    GPtr<GFxFont> pFont;

    GPtr<GFxTextureGlyphData> pTGData;

    GFxResourceBinding *pBinding;

    GFxResourceKey FontKey;

    bool HandlerArrayFlag;
    union {
        DisposeHandler *pHandler;
        GTL::garray<DisposeHandler *> *pHandlerArray;
    };

    SInt16 LowerCaseTop;
    SInt16 UpperCaseTop;
};

#endif
