#ifndef INC_GFxFontGlyphPacker_H
#define INC_GFxFontGlyphPacker_H

#include "GTLTypes.h"
#include "GTypes2DF.h"
#include "GFxLoader.h"
#include "GFxFontResource.h"

#ifndef GFC_NO_FONT_GLYPH_PACKER
#include "GCompoundShape.h"
#include "GRectPacker.h"
#include "GRasterizer.h"
#include "GFxShape.h"
#include "GFxShapeBase.h"

class GFxFontGlyphPacker
{

    struct GlyphInfo
    {
        GFxFontResource *pFont;
        UInt GlyphIndex;
        UInt GlyphReuse;
        UInt TextureIdx;
        GRectF PixBounds;
        GPointF PixOrigin;
    };

    struct GlyphGeometryKey
    {
        const GFxFontResource *pFont;
        const GFxShapeBase *pShape; // the glyph shapes are GFxConstShapeNoStyles (0x0095DC05)
        UInt32 Hash;

        GlyphGeometryKey() : pFont(0), pShape(0), Hash(0)
        {
        }
        GlyphGeometryKey(const GFxFontResource *fontArg, const GFxShapeBase *shapeArg, UInt32 hashArg)
            : pFont(fontArg), pShape(shapeArg), Hash(hashArg)
        {
        }
        size_t operator()(const GlyphGeometryKey &dataArg) const
        {
            return (size_t)dataArg.Hash ^ ((size_t)dataArg.pFont >> 6) ^ (size_t)dataArg.pFont;
        }
        bool operator==(const GlyphGeometryKey &cmpWithArg) const
        {
            return pFont == cmpWithArg.pFont && pShape->vf08(*cmpWithArg.pShape);
        }
    };

  public:
    GFxFontGlyphPacker(GFxFontPackParams *params, GFxImageCreator *pimageCreator, GFxRenderConfig *prenderConfig,
                       GFxLog *plog, GFxResourceId *ptextureIdGen, bool threadedLoading);
    ~GFxFontGlyphPacker();

    void Generate(const GTL::garray<GFxFontResource *> &fonts);

  private:
    GFxFontGlyphPacker(const GFxFontGlyphPacker &);
    const GFxFontGlyphPacker &operator=(const GFxFontGlyphPacker &);

    __declspec(noalias) void CreateTextureGlyphData(GTL::garray<GlyphInfo> *glyphs, GFxFontResource *f);
    UInt packGlyphRects(GTL::garray<GlyphInfo> *glyphs, UInt start, UInt end, UInt texIdx);
    __declspec(noalias) UInt packGlyphRects(GTL::garray<GlyphInfo> *glyphs);
    void rasterizeGlyph(GImage *texImage, GlyphInfo *gi);
    __declspec(noalias) void generateTextures(GTL::garray<GlyphInfo> *glyphs, UInt numTextures);

    typedef GTL::ghash<GlyphGeometryKey, UInt, GlyphGeometryKey> GlyphGeometryHashType;

    GFxFontPackParams *pFontPackParams;

    GFxFontPackParams::TextureConfig PackTextureConfig;

    GFxResourceId *pTextureIdGen;
    GPtr<GFxImageCreator> pImageCreator;
    GPtr<GFxRenderConfig> pRenderConfig;
    GPtr<GFxLog> pLog;

    GRectPacker Packer;
    GRasterizer Rasterizer;
    GCompoundShape CompoundShape;
    GlyphGeometryHashType GlyphGeometryHash;
    bool ThreadedLoading;
};

#endif

extern void GFx_GenerateFontBitmaps(GFxFontPackParams *params, const GTL::garray<GFxFontResource *> &fonts,
                                    GFxImageCreator *pimageCreator, GFxRenderConfig *prenderConfig, GFxLog *plog,
                                    GFxResourceId *pidGenerator, bool threadedLoading);

#endif
