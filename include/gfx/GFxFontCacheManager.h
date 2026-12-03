#ifndef INC_GFxFontCacheManager_H
#define INC_GFxFontCacheManager_H

#include "GTLTypes.h"
#include "GFxTextLineBuffer.h"
#include "GRenderer.h"
#include "GContainers.h"
#include "GStroker.h"
class GFxShapeBase;

#ifndef GFC_NO_GLYPH_CACHE
#include "GFxGlyphCache.h"
#endif

struct GFxBatchPackageData : public GNewOverrideBase
{
    typedef GRenderer::BitmapDesc BitmapDesc;

    struct BatchInfo
    {
        UInt Index;
        UInt ImageUseCount;
        UInt Count;
        const GTexture *pTexture;

        void Clear()
        {
            Count = ImageUseCount = Index = 0;
            pTexture = 0;
        }
    };

    struct GlyphVerifier
    {
        GFxGlyphParam GlyphParam;
#ifndef GFC_NO_GLYPH_CACHE
        GFxGlyphNode *pGlyph;
        UInt16 FontSize;
        UInt16 GlyphScale;
#endif
        const GTexture *pTexture;
        UInt16 TextureWidth;
        UInt16 TextureHeight;
    };

    struct BatchInfoKey
    {
      public:
        const GTexture *pTexture;
        UInt Layer;

        BatchInfoKey() : pTexture(0)
        {
        }
        BatchInfoKey(const GTexture *ptArg, UInt layerArg) : pTexture(ptArg), Layer(layerArg)
        {
        }

        size_t operator()(const BatchInfoKey &dataArg) const
        {
            return (((size_t)dataArg.pTexture) >> 6) ^ (size_t)dataArg.pTexture ^ (size_t)dataArg.Layer;
        }
        bool operator==(const BatchInfoKey &bikArg) const
        {
            return pTexture == bikArg.pTexture && Layer == bikArg.Layer;
        }
    };

    typedef GTL::ghash<BatchInfoKey, BatchInfo, BatchInfoKey> BatchDescHash;

    BatchDescHash BatchDesc;
    GTL::garray<BitmapDesc> Batch;
    GTL::garray<GlyphVerifier> BatchVerifier;
    GRenderer::CachedData BatchCache;
    bool VectorRenderingRequired;
    bool FailedGlyphs;

    void RemoveAll()
    {
        BatchCache.ReleaseData(GRenderer::Cached_BitmapList);
        BatchDesc.clear();
        Batch.resize(0);
        BatchVerifier.resize(0);
        VectorRenderingRequired = false;
        FailedGlyphs = false;
    }

    GFxBatchPackageData() : VectorRenderingRequired(false), FailedGlyphs(false)
    {
    }

    GINLINE ~GFxBatchPackageData()
    {
        BatchCache.ReleaseData(GRenderer::Cached_BitmapList);
    }
};

struct GFxBatchPackage : public GPodDListNode<GFxBatchPackage>
{
    GFxBatchPackageData *Package;
    GFxFontCacheManagerImpl *Owner;
};

struct GFxFontHashOp
{
    size_t operator()(const GFxFontResource *trArg)
    {
        return (((size_t)trArg) >> 6) ^ (size_t)trArg;
    }
};

class GFxFontCacheManagerImpl : public GNewOverrideBase
{
    enum
    {
#ifndef GFC_NO_GLYPH_CACHE
        SubpixelSizeScale = GFxGlyphRasterCache::SubpixelSizeScale,
#endif
        ShapePageSize = 256 - 2 - 8 - 4
    };

    class FontDisposeHandler : public GFxFontResource::DisposeHandler
    {
      public:
        void Bind(GFxFontCacheManagerImpl *cacheArg)
        {
            pCache = cacheArg;
        }
        virtual void OnDispose(GFxFontResource *fontArg)
        {
            pCache->CleanUpFont(fontArg);
        }

      private:
        GFxFontCacheManagerImpl *pCache;
    };

    struct RenEventHandler : public GRenderer::EventHandler
    {
        RenEventHandler()
        {
        }
        void Bind(GFxFontCacheManagerImpl *selfArg)
        {
            pSelf = selfArg;
        }
        virtual void OnEvent(GRenderer *prenderer, GRenderer::EventHandler::EventType changeType);
        GFxFontCacheManagerImpl *pSelf;
    };

    struct VectorGlyphShape : public GPodDListNode<VectorGlyphShape>
    {
        enum
        {
            LockGlyphFlag = 0x80
        };

        GFxFontResource *pFont;
        UInt16 GlyphIndex;
        UInt8 HintedGlyphSize;
        UInt8 Flags;
        GFxShapeNoStyles *pShape;
    };

    struct VectorGlyphKey
    {
        GFxFontResource *pFont;
        UInt16 GlyphIndex;
        UInt8 HintedGlyphSize;
        UInt8 Flags;

        VectorGlyphKey()
        {
        }
        VectorGlyphKey(GFxFontResource *fontArg, UInt glyphIndexArg, UInt hintedGlyphSizeArg, UInt flagsArg)
            : pFont(fontArg), GlyphIndex((UInt16)glyphIndexArg), HintedGlyphSize((UInt8)hintedGlyphSizeArg),
              Flags((UInt8)flagsArg & (GFxFont::FF_Bold | GFxFont::FF_Italic))
        {
        }

        size_t operator()(const VectorGlyphKey &keyArg) const
        {
            return (((size_t)keyArg.pFont) >> 6) ^ (size_t)keyArg.pFont ^ (size_t)keyArg.GlyphIndex ^
                   (size_t)keyArg.HintedGlyphSize ^ (size_t)keyArg.Flags;
        }

        bool operator==(const VectorGlyphKey &keyArg) const
        {
            return pFont == keyArg.pFont && GlyphIndex == keyArg.GlyphIndex &&
                   HintedGlyphSize == keyArg.HintedGlyphSize && Flags == keyArg.Flags;
        }
    };

  public:
    typedef GRenderer::Matrix Matrix;
    typedef GRenderer::Cxform Cxform;
    typedef GRenderer::BitmapDesc BitmapDec;

    GFxFontCacheManagerImpl();
    ~GFxFontCacheManagerImpl();

    void Init(const GFxFontCacheManager::TextureConfig &config);
    void SetMaxVectorCacheSize(UInt nArg)
    {
        MaxVectorCacheSize = nArg;
    }
    void SetFauxItalicAngle(Float a);
    void SetFauxBoldRatio(Float rArg)
    {
        FauxBoldRatio = rArg;
    }
    void SetNumLockedFrames(UInt nArg)
    {
        LockedFrameCount = nArg;
        NumLockedFrames = nArg;
    }

    void InitTextures(GRenderer *ren);

    void InvalidateAll();
    void RemoveAll();

    bool VerifyBatchPackage(const GFxBatchPackage *bp, GFxDisplayContext &context, Float heightRatio);

    GFxBatchPackage *CreateBatchPackage(GFxBatchPackage *bp, const GFxTextLineBuffer::Iterator &linesIt,
                                        GFxDisplayContext &context, const GPointF &lnOffset,
                                        GFxLineBufferGeometry *geom, const GFxTextFieldParam &param,
                                        UInt numGlyphsInBatch);

    void ReleaseBatchPackage(GFxBatchPackage *bp);
    void CleanUpFont(GFxFontResource *font);

    void DisplayBatchPackage(GFxBatchPackage *bp, GFxDisplayContext &context, const Matrix &displayMatrix,
                             const Cxform &cx);

    bool GlyphFits(const GRectF &bounds, UInt fontSize, Float heightRatio, const GFxGlyphParam &param,
                   Float maxRasterScale) const;

    bool IsVectorRenderingRequired(GFxBatchPackage *bpArg)
    {
        return !bpArg || (bpArg->Package && bpArg->Package->VectorRenderingRequired);
    }

    UInt GetTextureGlyphMaxHeight() const
    {
#ifndef GFC_NO_GLYPH_CACHE
        return Cache.GetMaxGlyphHeight();
#else
        return 0;
#endif
    }

    GFxShapeCharacterDef *GetGlyphShape(GFxFontResource *font, UInt index, UInt glyphSize, bool fauxBold,
                                        bool fauxItalic, GFxLog *log);

    GFxShapeCharacterDef *GetGlyphShape_NoLock(GFxFontResource *font, UInt index, UInt glyphSize, bool fauxBold,
                                               bool fauxItalic, GFxLog *log);

    const GRectF &AdjustBounds(GRectF *bounds, bool fauxBold, bool fauxItalic) const;

    void UnlockAllGlyphs();

  private:
    GFxFontCacheManagerImpl(const GFxFontCacheManagerImpl &);
    const GFxFontCacheManagerImpl &operator=(const GFxFontCacheManagerImpl &);

    typedef GTL::ghash_set<GFxFontResource *, GFxFontHashOp> FontSetType;

    void setRenderer(GRenderer *pRenderer);
    bool resolveTextureGlyph(GFxBatchPackageData::GlyphVerifier *gv, const GFxGlyphParam &gp, bool canUseRaster,
                             const GFxShapeCharacterDef *shape, GFxDisplayContext &context, bool canUseTgd);

    void fillBatchPackage(GFxBatchPackageData *pd, const GFxTextLineBuffer::Iterator &linesIt,
                          GFxDisplayContext &context, const GPointF &lnOffset, GFxLineBufferGeometry *geom,
                          const GFxTextFieldParam &textFieldParam, UInt numGlyphsInBatch);

    bool isOuterContourCW(const GCompoundShape &shape) const;
    void copyAndTransformShape(GFxShapeNoStyles *dst, const GFxShapeBase *src, GRectF *bbox, bool fauxBold,
                               bool fauxItalic);

    inline UInt snapFontSizeToRamp(UInt fontSize) const;

    typedef GPodStructAllocator<GFxBatchPackage> BatchPackageStorageType;
    typedef GPodDList<GFxBatchPackage> BatchPackageListType;
    typedef GTL::ghash<VectorGlyphKey, VectorGlyphShape *, VectorGlyphKey> VectorGlyphCacheType;

    GRenderer *pRenderer;
    FontDisposeHandler FontDisposer;
    RenEventHandler FrameHandler;
    bool LockAllInFrame;
    bool RasterCacheWarning;
    bool VectorCacheWarning;
    UInt NumLockedFrames;
    UInt LockedFrameCount;
    BatchPackageStorageType BatchPackageStorage;
    BatchPackageListType BatchPackageQueue;
#ifndef GFC_NO_GLYPH_CACHE
    GFxGlyphRasterCache Cache;
    static UInt FontSizeRamp[];
    UByte FontSizeMap[256];
#endif
    FontSetType KnownFonts;
    GPodStructAllocator<VectorGlyphShape> VectorGlyphShapeStorage;
    GPodDList<VectorGlyphShape> VectorGlyphShapeList;
    VectorGlyphCacheType VectorGlyphCache;
    GStroker Stroker;
    GCompoundShape TmpShape1;
    GCompoundShape TmpShape2;

    UInt MaxVectorCacheSize;
    Float FauxItalicAngle;
    Float FauxBoldRatio;
    GMatrix2D ItalicMtx;
    GLock StateLock;
};

#endif
