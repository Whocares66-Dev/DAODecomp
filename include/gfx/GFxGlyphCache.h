#ifndef INC_GFxGlyphCache_H
#define INC_GFxGlyphCache_H

#ifndef GFC_NO_GLYPH_CACHE
#include "GTLTypes.h"
#include "GRenderer.h"
#include "GContainers.h"
#include "GImage.h"
#include "GRasterizer.h"
#include "GCompoundShape.h"
#include "GFxGlyphFitter.h"
#include "GFxGlyphParam.h"
#include "GFxLog.h"

class GFxFontResource;
class GFxShapeCharacterDef;
class GFxShapeBase;
class GFxGlyphRaster;

struct GFxGlyphRect
{
    UInt16 x, y, w, h;
    GFxGlyphRect()
    {
    }
    GFxGlyphRect(UInt x_Arg, UInt y_Arg, UInt w_Arg, UInt h_Arg)
        : x(UInt16(x_Arg)), y(UInt16(y_Arg)), w(UInt16(w_Arg)), h(UInt16(h_Arg))
    {
    }
};

struct GFxGlyphNode;
struct GFxGlyphBand;

struct GFxGlyphDynaSlot : GPodDListNode<GFxGlyphDynaSlot>
{
    enum
    {
        LockFlag = 0x8000U,
        FullFlag = 0x4000U,
        Mask = 0xC000U
    };

    GFxGlyphNode *pRoot;
    GFxGlyphDynaSlot *pPrevInBand;
    GFxGlyphDynaSlot *pNextInBand;
    GFxGlyphDynaSlot *pPrevActive;
    GFxGlyphDynaSlot *pNextActive;
    GFxGlyphBand *pBand;
    UInt16 TextureId;
    UInt16 x, w;
    UInt16 Failures;
};

struct GFxGlyphDynaSlot_Band
{
    inline static void SetPrev(GFxGlyphDynaSlot *selfArg, GFxGlyphDynaSlot *whatArg)
    {
        selfArg->pPrevInBand = whatArg;
    }
    inline static void SetNext(GFxGlyphDynaSlot *selfArg, GFxGlyphDynaSlot *whatArg)
    {
        selfArg->pNextInBand = whatArg;
    }
    inline static const GFxGlyphDynaSlot *GetPrev(const GFxGlyphDynaSlot *selfArg)
    {
        return selfArg->pPrevInBand;
    }
    inline static const GFxGlyphDynaSlot *GetNext(const GFxGlyphDynaSlot *selfArg)
    {
        return selfArg->pNextInBand;
    }
    inline static GFxGlyphDynaSlot *GetPrev(GFxGlyphDynaSlot *selfArg)
    {
        return selfArg->pPrevInBand;
    }
    inline static GFxGlyphDynaSlot *GetNext(GFxGlyphDynaSlot *selfArg)
    {
        return selfArg->pNextInBand;
    }
};

struct GFxGlyphDynaSlot_Active
{
    inline static void SetPrev(GFxGlyphDynaSlot *selfArg, GFxGlyphDynaSlot *whatArg)
    {
        selfArg->pPrevActive = whatArg;
    }
    inline static void SetNext(GFxGlyphDynaSlot *selfArg, GFxGlyphDynaSlot *whatArg)
    {
        selfArg->pNextActive = whatArg;
    }
    inline static const GFxGlyphDynaSlot *GetPrev(const GFxGlyphDynaSlot *selfArg)
    {
        return selfArg->pPrevActive;
    }
    inline static const GFxGlyphDynaSlot *GetNext(const GFxGlyphDynaSlot *selfArg)
    {
        return selfArg->pNextActive;
    }
    inline static GFxGlyphDynaSlot *GetPrev(GFxGlyphDynaSlot *selfArg)
    {
        return selfArg->pPrevActive;
    }
    inline static GFxGlyphDynaSlot *GetNext(GFxGlyphDynaSlot *selfArg)
    {
        return selfArg->pNextActive;
    }
};

struct GFxGlyphNode
{
    GFxGlyphParam Param;
    GFxGlyphDynaSlot *pSlot;
    GFxGlyphNode *pNext;
    GFxGlyphNode *pNex2;
    GFxGlyphRect Rect;
    GPoint<SInt16> Origin;
};

struct GFxGlyphBand
{
    UInt16 TextureId;
    UInt16 y, h;
    UInt16 RightSpace;
    GPodDList2<GFxGlyphDynaSlot, GFxGlyphDynaSlot_Band> Slots;
};

class GFxGlyphScanlineFilter
{
  public:
    GFxGlyphScanlineFilter(Float rimArg, Float secondArg, Float tertArg)
    {
        Float normVar = 1.0f / (rimArg + secondArg * 2 + tertArg * 2);
        rimArg *= normVar;
        secondArg *= normVar;
        tertArg *= normVar;
        for (UInt iVar = 0; iVar < 256; iVar++)
        {
            Primary[iVar] = (UByte)floorf(rimArg * iVar);
            Secondary[iVar] = (UByte)floorf(secondArg * iVar);
            Tertiary[iVar] = (UByte)floorf(tertArg * iVar);
        }
    }

    void Filter(const UByte *srcArg, UByte *dstArg) const
    {
        UByte vVar = srcArg[2];
        dstArg[0] = UByte(dstArg[0] + Tertiary[vVar]);
        dstArg[1] = UByte(dstArg[1] + Secondary[vVar]);
        dstArg[2] = UByte(dstArg[2] + Primary[vVar]);
        dstArg[3] = UByte(dstArg[3] + Secondary[vVar]);
        dstArg[4] = UByte(dstArg[4] + Tertiary[vVar]);
    }

  private:
    UByte Primary[256];
    UByte Secondary[256];
    UByte Tertiary[256];
};

class GFxTextureUpdatePacker
{
  public:
    GFxTextureUpdatePacker(UInt widthArg, UInt heightArg)
        : Width(widthArg), Height(heightArg), LastX(0), LastY(0), LastMaxHeight(0)
    {
    }

    UInt GetWidth() const
    {
        return Width;
    }
    UInt GetHeight() const
    {
        return Height;
    }

    void Reset()
    {
        LastX = 0;
        LastY = 0;
        LastMaxHeight = 0;
    }

    bool Allocate(UInt wArg, UInt hArg, UInt *xArg, UInt *yArg)
    {
        if (LastX + wArg <= Width && LastY + hArg <= Height)
        {
            *xArg = LastX;
            *yArg = LastY;
            LastX += wArg;
            if (hArg > LastMaxHeight)
                LastMaxHeight = hArg;
            return true;
        }

        LastY += LastMaxHeight;
        if (LastY + hArg <= Height)
        {
            *xArg = 0;
            *yArg = LastY;
            LastX = wArg;
            LastMaxHeight = hArg;
            return true;
        }
        return false;
    }

  private:
    UInt Width, Height, LastX, LastY, LastMaxHeight;
};

class GFxGlyphSlotQueue
{
  public:
    enum
    {

        MaxSlotFailures = 16
    };

    GFxGlyphSlotQueue();

    void RemoveAll();
    void Init(UInt firstTexture, UInt numTextures, UInt textureWidth, UInt textureHeight, UInt maxSlotHeight);

    UInt GetMaxSlotHeight() const
    {
        return MaxSlotHeight;
    }

    UInt GetNumPacked() const
    {
        return (UInt)GlyphHTable.size();
    }

    static void LockSlot(GFxGlyphDynaSlot *slotArg)
    {
        slotArg->TextureId |= GFxGlyphDynaSlot::LockFlag;
    }
    static void UnlockSlot(GFxGlyphDynaSlot *slotArg)
    {
        slotArg->TextureId &= ~GFxGlyphDynaSlot::LockFlag;
    }

    static void LockGlyph(GFxGlyphNode *rArg)
    {
        LockSlot(rArg->pSlot);
    }
    static void UnlockGlyph(GFxGlyphNode *rArg)
    {
        UnlockSlot(rArg->pSlot);
    }

    void UnlockAllGlyphs();
    void CleanUpTexture(UInt textureId);
    void CleanUpFont(const GFxFontResource *font);

    void SendGlyphToBack(GFxGlyphNode *rArg)
    {
        SlotQueue.SendToBack(rArg->pSlot);
    }

    GFxGlyphNode *FindGlyph(const GFxGlyphParam &gp);
    GFxGlyphNode *AllocateGlyph(const GFxGlyphParam &gp, UInt w, UInt h);

    UInt ComputeUsedArea() const;

  private:
    typedef GTL::ghash<GFxGlyphParam, GFxGlyphNode *, GFxGlyphParam> CachedGlyphsType;
    typedef GPodDList2<GFxGlyphDynaSlot, GFxGlyphDynaSlot_Active> ActiveSlotsType;

    GFxGlyphNode *packGlyph(UInt w, UInt h, GFxGlyphNode *glyph);
    GFxGlyphNode *packGlyph(UInt w, UInt h, GFxGlyphDynaSlot *slot);
    GFxGlyphNode *findSpaceInSlots(UInt w, UInt h);
    GFxGlyphDynaSlot *initNewSlot(GFxGlyphBand *band, UInt x, UInt w);
    GFxGlyphNode *allocateNewSlot(UInt w, UInt h);
    void splitSlot(GFxGlyphDynaSlot *slot, UInt w);
    void splitGlyph(GFxGlyphDynaSlot *slot, bool left, UInt w);
    bool checkDistance(GFxGlyphDynaSlot *slot) const;
    GFxGlyphDynaSlot *mergeSlotWithNeighbor(GFxGlyphDynaSlot *slot);
    void mergeSlots(GFxGlyphDynaSlot *from, GFxGlyphDynaSlot *to, UInt w);
    GFxGlyphNode *extrudeOldSlot(UInt w, UInt h);
    void releaseGlyphTree(GFxGlyphNode *glyph);
    void releaseSlot(GFxGlyphDynaSlot *slot);
    void computeGlyphArea(const GFxGlyphNode *glyph, UInt *used) const;
    static const GFxGlyphNode *findFontInSlot(GFxGlyphNode *glyph, const GFxFontResource *font);

    UInt MinSlotSpace;
    UInt FirstTexture;
    UInt NumTextures;
    UInt TextureWidth;
    UInt TextureHeight;
    UInt MaxSlotHeight;
    UInt NumBandsInTexture;

    GPodStructAllocator<GFxGlyphDynaSlot> Slots;
    GPodDList<GFxGlyphDynaSlot> SlotQueue;
    UInt SlotQueueSize;
    ActiveSlotsType ActiveSlots;
    GPodStructAllocator<GFxGlyphNode> Glyphs;
    GPodVector<GFxGlyphBand> Bands;
    CachedGlyphsType GlyphHTable;

    UInt NumUsedBands;
};

const Float GFx_OutlineRatio = 0.1f;

class GFxGlyphRasterCache : public GNewOverrideBase
{
    enum
    {
        TexturePoolSize = 32,
        MissingGlyph = 0xFFFF
    };

    class TextureEventHandler : public GTexture::ChangeHandler
    {
      public:
        TextureEventHandler() : pCache(0), TextureId(~0U)
        {
        }
        void Bind(GFxGlyphRasterCache *cacheArg, UInt textureIdArg)
        {
            pCache = cacheArg;
            TextureId = textureIdArg & ~GFxGlyphDynaSlot::LockFlag;
        }
        virtual void OnChange(GRenderer *, EventType changeTypeArg)
        {
            if (changeTypeArg == Event_DataLost)
                pCache->CleanUpTexture(TextureId, false);
            else if (changeTypeArg == Event_RendererReleased)
                pCache->CleanUpTexture(TextureId, true);
        }

        virtual bool Recreate(GRenderer *)
        {
            return pCache->RecreateTexture(TextureId);
        }

      private:
        GFxGlyphRasterCache *pCache;
        UInt TextureId;
    };

  public:
    enum
    {
        SubpixelSizeScale = 16
    };

    GFxGlyphRasterCache();
    ~GFxGlyphRasterCache();

    void RemoveAll();
    void Init(UInt texWidth, UInt texHeight, UInt maxNumTextures, UInt maxSlotHeight, UInt slotPadding,
              UInt texUpdWidth, UInt texUpdHeight);

    void InitTextures(GRenderer *ren);

    Float GetScaleU() const
    {
        return ScaleU;
    }
    Float GetScaleV() const
    {
        return ScaleV;
    }
    UInt GetMaxSlotHeight() const
    {
        return MaxSlotHeight;
    }
    UInt GetMaxGlyphHeight() const
    {
        return MaxSlotHeight - 2 * SlotPadding;
    }
    UInt GetMaxNumTextures() const
    {
        return MaxNumTextures;
    }

    void CleanUpTexture(UInt textureId, bool release);
    bool RecreateTexture(UInt textureId);
    void CleanUpFont(const GFxFontResource *font);
    void UpdateTextures(GRenderer *ren);

    void CalcGlyphParam(Float originalFontSize, UInt snappedFontSize, Float heightRatio, Float glyphHeight,
                        const GFxGlyphParam &textParam, GFxGlyphParam *glyphParam, UInt16 *subpixelSize,
                        UInt16 *glyphScale) const;

    GFxGlyphNode *GetGlyph(GRenderer *ren, const GFxGlyphParam &gp, bool canUseRaster,
                           const GFxShapeCharacterDef *shape, UInt subpixelSize, GFxLog *log);
    GTexture *GetGlyphTexture(const GFxGlyphNode *glyphArg) const
    {
        return Textures[glyphArg->pSlot->TextureId & ~GFxGlyphDynaSlot::Mask].pTexture;
    }
    static UInt GetTextureId(const GFxGlyphNode *glyphArg)
    {
        return glyphArg->pSlot->TextureId & ~GFxGlyphDynaSlot::Mask;
    }

    bool VerifyGlyphAndSendBack(const GFxGlyphParam &gpArg, GFxGlyphNode *glyphArg)
    {
        if (gpArg == glyphArg->Param)
        {
            SlotQueue.SendGlyphToBack(glyphArg);
            return true;
        }
        return false;
    }

    static void LockGlyph(GFxGlyphNode *glyphArg)
    {
        GFxGlyphSlotQueue::LockGlyph(glyphArg);
    }

    static void UnlockGlyph(GFxGlyphNode *glyphArg)
    {
        GFxGlyphSlotQueue::UnlockGlyph(glyphArg);
    }

    void UnlockAllGlyphs()
    {
        SlotQueue.UnlockAllGlyphs();
    }

  private:
    GFxGlyphRasterCache(const GFxGlyphRasterCache &);
    const GFxGlyphRasterCache &operator=(const GFxGlyphRasterCache &);

    struct TextureType
    {
        GTexture *pTexture;
        TextureEventHandler Handler;
        UInt NumGlyphsToUpdate;
    };

    struct GlyphUpdateType
    {
        GTexture::UpdateRect Rect;
        UInt TextureId;
    };

    void releaseAllTextures();
    bool initTextureIfRequired(GRenderer *ren, UInt textureId);
    void filterScanline(const UByte *src, UByte *dst, UInt len);
    void stackBlur(GImage &img, UInt sx, UInt sy, UInt w, UInt h, UInt rx, UInt ry);
    void recursiveBlur(GImage &img, UInt sx, UInt sy, UInt w, UInt h, Float rx, Float ry);
    void strengthenImage(GImage &img, UInt sx, UInt sy, UInt w, UInt h, Float ratio, SInt bias);
    void makeKnockOutCopy(const GImage &img, UInt sx, UInt sy, UInt w, UInt h);
    void knockOut(GImage &img, UInt sx, UInt sy, UInt w, UInt h);

    GFxGlyphNode *rasterizeAndPack(GRenderer *ren, const GFxGlyphParam &gp, bool canUseRaster,
                                   const GFxShapeBase *shape, UInt subpixelSize, GFxLog *log);

    UInt TextureWidth;
    UInt TextureHeight;
    UInt MaxNumTextures;
    UInt MaxSlotHeight;
    UInt SlotPadding;
    Float ScaleU;
    Float ScaleV;
    GPodBVector<GlyphUpdateType> GlyphsToUpdate;
    GPodVector<GTexture::UpdateRect> RectsToUpdate;
    TextureType Textures[TexturePoolSize];

    GPtr<GImage> TexUpdBuffer;
    GFxTextureUpdatePacker TexUpdPacker;
    GPtr<GImage> KnockOutCopy;
    GPodVector<UInt8> BlurStack;
    GPodVector<Float> BlurSum;
    GCompoundShape Shape;
    GRasterizer Rasterizer;
    GFxGlyphScanlineFilter ScanlineFilter;
    GFxGlyphFitter Fitter;
    GFxGlyphSlotQueue SlotQueue;
};

#endif

#endif
