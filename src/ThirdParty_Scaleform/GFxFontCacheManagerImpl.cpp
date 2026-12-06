// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxPlayerImpl.h"
#include "gfx/GFxShapeBase.h"
#include "gfx/GFxShapeNoStyles.h"
#include "gfx/GFxShapeCharacterDef.h"
#include "gfx/GFxFontCacheManager.h"
#include "gfx/GAtomic.h"
#include "gfx/GMemory.h"
#include "gfx/GFxGlyphCache.h"
#include "Math/VectorUA4f.h"
#include "GFxFontCacheManager.h"
#include "GRenderer/EventHandler.h"

// FUNCTION: 0x009724D0 GRenderer::EventHandler::`scalar deleting destructor'

// FUNCTION: 0x009724F0 GFxGlyphParam::operator==

// FUNCTION: 0x00972550 GFxTextLineBuffer::GlyphEntry::GetFontSize

// FUNCTION: 0x00972590 GFxTextLineBuffer::GlyphEntry::GetAdvance

// FUNCTION: 0x009725B0 GFxTextLineBuffer::GlyphIterator::operator++

struct GFxFontCacheListNode
{
    GFxFontCacheListNode *prev;
    GFxFontCacheListNode *next;
    char pad8[7];
    unsigned char flags;
};

struct GFxFontCacheSweepState
{
    char pad0[0x14];
    bool enabled;
    bool flag15;
    bool flag16;
    char pad17;
    int resetCount;
    int counter;
    char pad20[0x764 - 0x20];
    char sub764[0x8fc - 0x764];
    GFxFontCacheListNode listHead;
    char pad90c[0x9fc - 0x90c];
    GLock lock;
};

// FUNCTION: 0x00972610 GFxTextLineBuffer::Line::GetBaseLineOffset

// From src/ThirdParty_Scaleform/0x00972640_FUN_00972640.cpp
// FUNCTION: 0x00972640
void GFxFontCacheManagerImpl::Init(const GFxFontCacheManager::TextureConfig &config)
{
    Cache.Init(config.TextureWidth, config.TextureHeight, config.MaxNumTextures, config.MaxSlotHeight,
               config.SlotPadding, config.TexUpdWidth, config.TexUpdHeight);
}

void GFxFontCacheManager::SetMaxVectorCacheSize(UInt nArg)
{
    pCache->SetMaxVectorCacheSize(MaxVectorCacheSize = nArg);
}

void GFxFontCacheManager::SetFauxItalicAngle(Float aArg)
{
    pCache->SetFauxItalicAngle(FauxItalicAngle = aArg);
}

void GFxFontCacheManager::SetFauxBoldRatio(Float rArg)
{
    pCache->SetFauxBoldRatio(FauxBoldRatio = rArg);
}

// From src/ThirdParty_Scaleform/0x00972670_FUN_00972670.cpp
// FUNCTION: 0x00972670 GFxFontCacheManagerImpl::snapFontSizeToRamp
UInt GFxFontCacheManagerImpl::snapFontSizeToRamp(UInt fontSize) const
{
    fontSize = fontSize + ((fontSize + 3) >> 2);
    fontSize = (fontSize <= 255) ? FontSizeRamp[FontSizeMap[fontSize] + 1] : 255;
    return fontSize;
}

// FUNCTION: 0x009726A0
bool GFxFontCacheManagerImpl::GlyphFits(const GRectF &boundsArg, UInt fontSizeArg, Float heightRatioArg,
                                        const GFxGlyphParam &aramArg, Float maxRasterScaleArg) const
{
    if (aramArg.BlurX || aramArg.BlurY || aramArg.Outline)
        return true;

    fontSizeArg = UInt(heightRatioArg * fontSizeArg + 0.5f);
    if (!aramArg.IsOptRead())
        fontSizeArg = snapFontSizeToRamp(fontSizeArg);

    UInt hVar =
        (UInt)ceilf(boundsArg.Bottom * fontSizeArg / 1024.0f) - (UInt)floorf(boundsArg.Top * fontSizeArg / 1024.0f) + 1;
    return hVar < GetTextureGlyphMaxHeight() * maxRasterScaleArg;
}

// FUNCTION: 0x00972830 std::ghash_set<GFxFontResource *,GFxFontHashOp,GFxFontHashOp,std::ghashset_cached_entry<GFxFontResource *,GFxFontHashOp> >::find_index_core<GFxFontResource *>

// Decrements a countdown under the lock; when it hits zero, clears bit 7 of
// every list node and refreshes.
// From src/ThirdParty_Scaleform/0x00972910_FUN_00972910.cpp
// FUNCTION: 0x00972910
void GFxFontCacheManagerImpl::UnlockAllGlyphs()
{
    GFxFontCacheSweepState *self = reinterpret_cast<GFxFontCacheSweepState *>(this);
    self->lock.Lock();
    if (self->enabled)
    {
        if (--self->counter == 0)
        {
            self->counter = self->resetCount;
            for (GFxFontCacheListNode *n = self->listHead.next; n != &self->listHead; n = n->next)
                n->flags &= 0x7f;
            reinterpret_cast<GFxGlyphSlotQueue *>(self->sub764)->UnlockAllGlyphs();
        }
    }
    self->flag15 = true;
    self->flag16 = true;
    self->lock.Unlock();
}

static __declspec(noinline) bool GFx_ClipBitmapDesc(GFxBatchPackageData::BitmapDesc *bdArg,
                                                    const GRectF &visibleRectArg);

// From src/ThirdParty_Scaleform/0x00972970_FUN_00972970.cpp
// FUNCTION: 0x00972970
void GFxFontCacheManagerImpl::RenEventHandler::OnEvent(GRenderer *renderer, GRenderer::EventHandler::EventType event)
{
    pSelf->UnlockAllGlyphs();
    if (event == GRenderer::EventHandler::Event_RendererReleased && pSelf->pRenderer && pSelf->pRenderer == renderer)
    {
        pSelf->pRenderer->RemoveEventHandler(&pSelf->FrameHandler);
        pSelf->pRenderer = 0;
    }
}

struct GFxGlyphHashKey
{
    unsigned a;
    unsigned short b;
    unsigned char c, d;
};

struct GFxGlyphHashEntry
{
    int next;
    GFxGlyphHashKey key;
    int value;
};

struct GFxGlyphHashTable
{
    int count;
    unsigned mask;
    GFxGlyphHashEntry entries[1];
};

static __forceinline unsigned HashGlyphKey(const GFxGlyphHashKey &k)
{
    return k.d ^ k.c ^ k.b ^ (k.a >> 6) ^ k.a;
}

// FUNCTION: 0x009729C0 std::ghash_set<GFxBatchPackageData::BatchInfo>::const_iterator::operator++

// FUNCTION: 0x00972A10 std::garray_base<GFxBatchPackageData::GlyphVerifier>::reserve

// FUNCTION: 0x00972AB0 GPodStructAllocator<GFxBatchPackage>::FreeAll

// FUNCTION: 0x00972AF0 GPodStructAllocator<GFxBatchPackage>::Allocate

inline bool GFxFontCacheManagerImpl::resolveTextureGlyph(GFxBatchPackageData::GlyphVerifier *gvArg,
                                                         const GFxGlyphParam &gpArg, bool canUseRasterArg,
                                                         const GFxShapeCharacterDef *shapeArg,
                                                         GFxDisplayContext &contextArg, bool canUseTgdArg)
{
    gvArg->GlyphParam = gpArg;
#ifndef GFC_NO_GLYPH_CACHE
    gvArg->pGlyph = 0;
#else
    GUNUSED(canUseRasterArg);
#endif
    gvArg->pTexture = 0;
    gvArg->TextureWidth = 0;
    gvArg->TextureHeight = 0;
    GFxTextureGlyphData *tgDataVar = 0;

    if (canUseTgdArg || shapeArg == 0)
        tgDataVar = gpArg.pFont->GetTextureGlyphData();

    if (tgDataVar)
    {
#ifndef GFC_NO_GLYPH_CACHE
        gvArg->FontSize = 0;
        gvArg->GlyphScale = 256;
#endif
        const GFxTextureGlyph &tgVar = tgDataVar->GetTextureGlyph(gpArg.GlyphIndex);
        GImageInfoBase *imageVar = tgVar.GetImageInfo(gpArg.pFont->GetBinding());
        if (imageVar)
        {
            gvArg->pTexture = imageVar->GetTexture(contextArg.GetRenderer());
            gvArg->TextureWidth = (UInt16)imageVar->GetWidth();
            gvArg->TextureHeight = (UInt16)imageVar->GetHeight();
        }
    }
#ifndef GFC_NO_GLYPH_CACHE
    else
    {
        gvArg->pGlyph = Cache.GetGlyph(contextArg.GetRenderer(), gpArg, canUseRasterArg, shapeArg, gvArg->FontSize,
                                       contextArg.pLog);
        if (gvArg->pGlyph)
        {
            gvArg->pTexture = Cache.GetGlyphTexture(gvArg->pGlyph);
            GFxGlyphRasterCache::LockGlyph(gvArg->pGlyph);
        }
        else
        {
            if (shapeArg != 0 && contextArg.pLog && RasterCacheWarning)
                contextArg.pLog->LogWarning("Warning: Increase raster glyph cache capacity - TextureConfig.\n");
            RasterCacheWarning = false;
            return false;
        }
    }
#endif
    return true;
}

// FUNCTION: 0x00972B60 GPodStructAllocator<GFxFontCacheManagerImpl::VectorGlyphShape>::FreeAll

// FUNCTION: 0x00972BA0 GPodStructAllocator<GFxFontCacheManagerImpl::VectorGlyphShape>::Allocate

// FUNCTION: 0x00972C10 std::ghash_set<GFxBatchPackageData::BatchInfo>::clear

// FUNCTION: 0x00972C50 std::ghash_set::remove_alt

void GFxFontCacheManager::InitTextures(GRenderer *renArg)
{
    pCache->InitTextures(renArg);
}

#ifndef GFC_NO_GLYPH_CACHE

UInt GFxFontCacheManagerImpl::FontSizeRamp[] = {0,  0,  2,  4,  6,  8,  12,  16,  18,  22,  26,  32,  36,  40, 45,
                                                50, 56, 64, 72, 80, 90, 108, 128, 147, 168, 194, 222, 256, 0};

#endif

void GFxFontCacheManagerImpl::RemoveAll()
{
    GLock::Locker lockVar(&StateLock);
    InvalidateAll();
    BatchPackageQueue.RemoveAll();
    BatchPackageStorage.FreeAll();
    FontSetType::iterator itVar = KnownFonts.begin();
    for (; itVar != KnownFonts.end(); ++itVar)
    {
        (*itVar)->RemoveDisposeHandler(&FontDisposer);
    }
    KnownFonts.clear();
    VectorGlyphShape *shVar = VectorGlyphShapeList.GetFirst();
    while (!VectorGlyphShapeList.IsNull(shVar))
    {
        shVar->pShape->Release();
        shVar = shVar->pNext;
    }
    VectorGlyphShapeStorage.FreeAll();
    VectorGlyphCache.clear();
}

// FUNCTION: 0x00972D00 std::ghash_set::add

// FUNCTION: 0x00972E00 GFxGlyphSlotQueue::SendGlyphToBack

// FUNCTION: 0x00972E30 GFxGlyphRasterCache::VerifyGlyphAndSendBack

GFxFontCacheManager::GFxFontCacheManager(const TextureConfig &configArg, bool enableDynamicCacheArg)
    : GFxState(State_FontCacheManager), DynamicCacheEnabled(enableDynamicCacheArg), MaxRasterScale(1),
      MaxVectorCacheSize(512), FauxItalicAngle(0.3f), FauxBoldRatio(0.055f), pCache(new GFxFontCacheManagerImpl())
{
    SetTextureConfig(configArg);
}

// From src/ThirdParty_Scaleform/0x00972E80_FUN_00972E80.cpp
// FUNCTION: 0x00972E80
void GFxFontCacheManager::SetTextureConfig(const TextureConfig &configArg)
{
    CacheTextureConfig = configArg;
    pCache->Init(configArg);
    pCache->SetMaxVectorCacheSize(MaxVectorCacheSize);
    pCache->SetFauxItalicAngle(FauxItalicAngle);
    pCache->SetFauxBoldRatio(FauxBoldRatio);
    pCache->SetNumLockedFrames(NumLockedFrames);
}

// FUNCTION: 0x009728A0
void GFxFontCacheManagerImpl::SetFauxItalicAngle(Float aArg)
{
    FauxItalicAngle = aArg;
    ItalicMtx = GMatrix2D::Shearing(0, -FauxItalicAngle);
}

static __forceinline UByte &HintedGlyphSizeByte(GFxShapeBase *shape)
{
    return (&shape->Flags2C)[1];
}

// FUNCTION: 0x00972EE0
bool GFxFontCacheManagerImpl::isOuterContourCW(const GCompoundShape &shapeArg) const
{
    UInt iVar, jVar;

    Float minX1Var = 1e10f;
    Float minY1Var = 1e10f;
    Float maxX1Var = -1e10f;
    Float maxY1Var = -1e10f;
    Float minX2Var = 1e10f;
    Float minY2Var = 1e10f;
    Float maxX2Var = -1e10f;
    Float maxY2Var = -1e10f;
    bool cwVar = true;

    for (iVar = 0; iVar < shapeArg.GetNumPaths(); ++iVar)
    {
        const GCompoundShape::SPath &athVar = shapeArg.GetPath(iVar);
        if (athVar.GetNumVertices() > 2)
        {
            GPointType v1Var = athVar.GetVertex(athVar.GetNumVertices() - 1);
            Float sumVar = 0;
            for (jVar = 0; jVar < athVar.GetNumVertices(); ++jVar)
            {
                const GPointType &v2Var = athVar.GetVertex(jVar);
                if (v2Var.x < minX1Var)
                    minX1Var = v2Var.x;
                if (v2Var.y < minY1Var)
                    minY1Var = v2Var.y;
                if (v2Var.x > maxX1Var)
                    maxX1Var = v2Var.x;
                if (v2Var.y > maxY1Var)
                    maxY1Var = v2Var.y;
                sumVar += v1Var.x * v2Var.y - v1Var.y * v2Var.x;
                v1Var = v2Var;
            }

            if (minX1Var < minX2Var || minY1Var < minY2Var || maxX1Var > maxX2Var || maxY1Var > maxY2Var)
            {
                minX2Var = minX1Var;
                minY2Var = minY1Var;
                maxX2Var = maxX1Var;
                maxY2Var = maxY1Var;
                cwVar = sumVar > 0;
            }
        }
    }
    return cwVar;
}

// FUNCTION: 0x009733C0 std::ghash_set<std::ghash_node<GFxBatchPackageData::BatchInfoKey,GFxBatchPackageData::BatchInfo,GFxBatchPackageData::BatchInfoKey> >::set_raw_capacity

void GFxFontCacheManagerImpl::InitTextures(GRenderer *renArg)
{
    setRenderer(renArg);
#ifndef GFC_NO_GLYPH_CACHE
    Cache.InitTextures(renArg);
#endif
}

// FUNCTION: 0x00973510 std::ghash_set::set_raw_capacity

// FUNCTION: 0x009737B0 std::ghash_set<std::ghash_node<GFxBatchPackageData::BatchInfoKey,GFxBatchPackageData::BatchInfo,GFxBatchPackageData::BatchInfoKey>,std::ghash_node<GFxBatchPackageData::BatchInfoKey,GFxBatchPackageData::BatchInfo,GFxBatchPackageData::BatchInfoKey>::node_hashf,std::ghash_node<GFxBatchPackageData::BatchInfoKey,GFxBatchPackageData::BatchInfo,GFxBatchPackageData::BatchInfoKey>::node_althashf,std::ghashset_entry<std::ghash_node<GFxBatchPackageData::BatchInfoKey,GFxBatchPackageData::BatchInfo,GFxBatchPackageData::BatchInfoKey>,std::ghash_node<GFxBatchPackageData::BatchInfoKey,GFxBatchPackageData::BatchInfo,GFxBatchPackageData::BatchInfoKey>::node_hashf> >::find_index_core<GFxBatchPackageData::BatchInfoKey>

// FUNCTION: 0x00973830 find_index_core
template ptrdiff_t GFxFontCacheManagerImpl::VectorGlyphCacheType::container::find_index_core<
    GFxFontCacheManagerImpl::VectorGlyphKey>(const GFxFontCacheManagerImpl::VectorGlyphKey &, size_t) const;

// FUNCTION: 0x00977740
GFxBatchPackage *GFxFontCacheManagerImpl::CreateBatchPackage(GFxBatchPackage *bpArg,
                                                             const GFxTextLineBuffer::Iterator &linesItArg,
                                                             GFxDisplayContext &contextArg, const GPointF &lnOffsetArg,
                                                             GFxLineBufferGeometry *geomArg,
                                                             const GFxTextFieldParam &aramArg, UInt numGlyphsInBatchArg)
{
    GLock::Locker lockVar(&StateLock);
    setRenderer(contextArg.GetRenderer());

    if (bpArg && bpArg->Owner == this)
    {

        if (bpArg->Package)
            if (numGlyphsInBatchArg)
                bpArg->Package->RemoveAll();
            else
                bpArg->Package = new GFxBatchPackageData;
    }
    else
    {
        if (bpArg)
            delete bpArg->Package;

        bpArg = BatchPackageStorage.Allocate();
        bpArg->Owner = this;
        bpArg->Package = new GFxBatchPackageData;
        BatchPackageQueue.PushBack(bpArg);
    }

    fillBatchPackage(bpArg->Package, linesItArg, contextArg, lnOffsetArg, geomArg, aramArg, numGlyphsInBatchArg);
#ifndef GFC_NO_GLYPH_CACHE
    Cache.UpdateTextures(contextArg.GetRenderer());
#endif
    return bpArg;
}

// Handles a character property and delegates to its associated handler.

// Removes a key from a chained glyph hash table.
// From src/ThirdParty_Scaleform/0x00973950_FUN_00973950.cpp
// FUNCTION: 0x00973950
void __fastcall FUN_00973950(GFxGlyphHashTable **self, void *, const GFxGlyphHashKey *key)
{
    GFxGlyphHashTable *t = *self;
    if (!t)
        return;
    unsigned a = key->a;
    unsigned b = key->b;
    unsigned char d = key->d, c = key->c;
    unsigned index = ((a >> 6) ^ (unsigned short)b ^ c ^ d ^ a) & t->mask;

    GFxGlyphHashEntry *e = &t->entries[index];
    if (e->next == -2)
        return;
    if ((HashGlyphKey(e->key) & t->mask) != index)
        return;
    unsigned hash = index;
    int prev = -1;
    while ((HashGlyphKey(e->key) & t->mask) != hash || e->key.a != a || e->key.b != (unsigned short)b ||
           e->key.c != c || e->key.d != d)
    {
        prev = index;
        index = e->next;
        if (index == (unsigned)-1)
            return;
        e = &t->entries[index];
    }
    if (hash == index)
    {
        if (e->next != -1)
        {
            GFxGlyphHashEntry *src = &t->entries[e->next];
            e->next = -2;
            ((Math::VectorUA4f *)e)->VectorUA4f::VectorUA4f(src);
            e = src;
        }
    }
    else
        t->entries[prev].next = e->next;
    e->next = -2;
    --(*self)->count;
}

// FUNCTION: 0x00973AA0 std::ghash_set::add

// FUNCTION: 0x00973DE0 GFxTextLineBuffer::GlyphIterator::GlyphIterator

// === FROM GFxFontCacheManager.cpp ===

// The game's GFxFontCacheManagerImpl is 0xA10 bytes, the SDK header's 0xA08:
// the allocation is the game's size.
static __forceinline GFxFontCacheManagerImpl *NewImpl()
{
    void *memory = GMemory::Alloc(0xA10);
    return memory ? ::new (memory) GFxFontCacheManagerImpl() : 0;
}

// FUNCTION: 0x00973E40 GFxTextLineBuffer::GlyphIterator::GlyphIterator

// FUNCTION: 0x00973F10 GFxBatchPackageData::RemoveAll

// === FROM RenEventHandler.cpp ===

// FUNCTION: 0x00973FC0
GFxFontCacheManagerImpl::GFxFontCacheManagerImpl()
    : pRenderer(0), LockAllInFrame(false), RasterCacheWarning(true), VectorCacheWarning(true), NumLockedFrames(1),
      LockedFrameCount(1), MaxVectorCacheSize(512), FauxItalicAngle(0.3f), FauxBoldRatio(0.055f)
{
    ItalicMtx = GMatrix2D::Shearing(0, -FauxItalicAngle);

    FontDisposer.Bind(this);
    FrameHandler.Bind(this);
#ifndef GFC_NO_GLYPH_CACHE
    UInt iVar;
    UInt rampVar = 0;
    for (iVar = 0; iVar < 256; ++iVar)
    {
        if (iVar > FontSizeRamp[rampVar + 1])
            ++rampVar;
        FontSizeMap[iVar] = (UByte)rampVar;
    }
#endif
}

// FUNCTION: 0x00974170
void GFxFontCacheManagerImpl::DisplayBatchPackage(GFxBatchPackage *bpArg, GFxDisplayContext &contextArg,
                                                  const Matrix &displayMatrixArg, const Cxform &cxArg)
{
    if (bpArg && bpArg->Owner == this && bpArg->Package)
    {
        GFxBatchPackageData *pdVar = bpArg->Package;

        if (pdVar->Batch.size() > 0)
        {
            GRenderer *rendererVar = contextArg.GetRenderer();
            rendererVar->SetCxform(cxArg);

            GRenderer::CacheProvider cacheProviderVar(&pdVar->BatchCache);

            for (UInt layerVar = 0; layerVar < 2; ++layerVar)
            {
                GFxBatchPackageData::BatchDescHash::iterator itVar = pdVar->BatchDesc.begin();
                UInt batchIndexVar;
                for (batchIndexVar = 0; itVar != pdVar->BatchDesc.end(); ++itVar)
                {
                    if (itVar->first.Layer == layerVar)
                    {
                        rendererVar->DrawBitmaps(&pdVar->Batch[0], (int)pdVar->Batch.size(), itVar->second.Index,
                                                 itVar->second.Count, itVar->second.pTexture, displayMatrixArg,
                                                 &cacheProviderVar);
                    }
                }
            }
        }
    }
}

// FUNCTION: 0x00974270 std::ghash_set<std::ghash_node<GFxBatchPackageData::BatchInfoKey,GFxBatchPackageData::BatchInfo,GFxBatchPackageData::BatchInfoKey> >::add<std::ghash_node<GFxBatchPackageData::BatchInfoKey,GFxBatchPackageData::BatchInfo,GFxBatchPackageData::BatchInfoKey>::node_ref>
template void GFxBatchPackageData::BatchDescHash::container::add<GTL::ghash_node<
    GFxBatchPackageData::BatchInfoKey, GFxBatchPackageData::BatchInfo, GFxBatchPackageData::BatchInfoKey>::node_ref>(
    const GTL::ghash_node<GFxBatchPackageData::BatchInfoKey, GFxBatchPackageData::BatchInfo,
                          GFxBatchPackageData::BatchInfoKey>::node_ref &,
    size_t);

// FUNCTION: 0x009745D0 GFxTextLineBuffer::Line::Begin

// FUNCTION: 0x00974610 GFxTextLineBuffer::Line::Begin

// From src/ThirdParty_Scaleform/0x009746B0_FUN_009746B0.cpp
// FUNCTION: 0x009746B0
GFxFontCacheManager::GFxFontCacheManager(bool enableDynamicCacheArg)
    : GFxState(GFxState::State_FontCacheManager), DynamicCacheEnabled(enableDynamicCacheArg), MaxRasterScale(1),
      MaxVectorCacheSize(512), FauxItalicAngle(0.28f), FauxBoldRatio(0.045f), NumLockedFrames(1), pCache(NewImpl())
{
    SetTextureConfig(TextureConfig());
}

// FUNCTION: 0x009747A0
static __declspec(noinline) bool GFx_ClipBitmapDesc(GFxBatchPackageData::BitmapDesc *bdArg,
                                                    const GRectF &visibleRectArg)
{
    GRectF clippedVar = bdArg->Coords;
    clippedVar.Intersect(visibleRectArg);
    if (clippedVar.IsEmpty())
    {
        bdArg->Coords = visibleRectArg;
        bdArg->Coords.Right = bdArg->Coords.Left;
        bdArg->Coords.Bottom = bdArg->Coords.Top;
        bdArg->TextureCoords.Right = bdArg->TextureCoords.Left;
        bdArg->TextureCoords.Bottom = bdArg->TextureCoords.Top;
        return false;
    }

    if (clippedVar != bdArg->Coords)
    {
        GRectF clippedTextureVar = bdArg->TextureCoords;

        if (bdArg->Coords.Left != clippedVar.Left)
            clippedTextureVar.Left = bdArg->TextureCoords.Left + (clippedVar.Left - bdArg->Coords.Left) *
                                                                     bdArg->TextureCoords.Width() /
                                                                     bdArg->Coords.Width();

        if (bdArg->Coords.Top != clippedVar.Top)
            clippedTextureVar.Top = bdArg->TextureCoords.Top + (clippedVar.Top - bdArg->Coords.Top) *
                                                                   bdArg->TextureCoords.Height() /
                                                                   bdArg->Coords.Height();

        if (bdArg->Coords.Right != clippedVar.Right)
            clippedTextureVar.Right = bdArg->TextureCoords.Right - (bdArg->Coords.Right - clippedVar.Right) *
                                                                       bdArg->TextureCoords.Width() /
                                                                       bdArg->Coords.Width();

        if (bdArg->Coords.Bottom != clippedVar.Bottom)
            clippedTextureVar.Bottom = bdArg->TextureCoords.Bottom - (bdArg->Coords.Bottom - clippedVar.Bottom) *
                                                                         bdArg->TextureCoords.Height() /
                                                                         bdArg->Coords.Height();

        bdArg->Coords = clippedVar;
        bdArg->TextureCoords = clippedTextureVar;
    }
    return true;
}

// FUNCTION: 0x00974AB0 GFxBatchPackageData::GFxBatchPackageData

// FUNCTION: 0x00974B30
void GFxFontCacheManagerImpl::CleanUpFont(GFxFontResource *fontArg)
{
    GLock::Locker lockVar(&StateLock);
    GFxFontResource **knownFontVar = KnownFonts.get(fontArg);
    if (knownFontVar)
    {
#ifndef GFC_NO_GLYPH_CACHE
        Cache.CleanUpFont(fontArg);
#endif
        fontArg->RemoveDisposeHandler(&FontDisposer);
        KnownFonts.remove(fontArg);
        GFxBatchPackage *bpVar = BatchPackageQueue.GetFirst();
        while (!BatchPackageQueue.IsNull(bpVar))
        {
            bool removeFlagVar = false;
            if (bpVar->Package)
            {
                for (UInt iVar = 0; iVar < bpVar->Package->BatchVerifier.size(); ++iVar)
                {
                    if (bpVar->Package->BatchVerifier[iVar].GlyphParam.pFont == fontArg)
                    {
                        removeFlagVar = true;
                        break;
                    }
                }
            }
            if (removeFlagVar)
            {

                delete bpVar->Package;
                bpVar->Package = 0;
            }
            bpVar = bpVar->pNext;
        }
    }
    VectorGlyphShape *shVar = VectorGlyphShapeList.GetFirst();
    while (!VectorGlyphShapeList.IsNull(shVar))
    {
        VectorGlyphShape *nextVar = shVar->pNext;
        if (shVar->pFont == fontArg)
        {

            shVar->pShape->Release();
            VectorGlyphCache.remove(
                VectorGlyphKey(shVar->pFont, shVar->GlyphIndex, shVar->HintedGlyphSize, shVar->Flags));
            VectorGlyphShapeList.Remove(shVar);
            VectorGlyphShapeStorage.Free(shVar);
        }
        shVar = nextVar;
    }
}

// FUNCTION: 0x00974D90
void GFxFontCacheManagerImpl::ReleaseBatchPackage(GFxBatchPackage *bpArg)
{
    GLock::Locker lockVar(&StateLock);
    if (bpArg)
    {
        if (bpArg->Owner != this)
        {
            delete bpArg->Package;
            bpArg->Package = 0;
        }
        else
        {
            delete bpArg->Package;
            BatchPackageQueue.Remove(bpArg);
            BatchPackageStorage.Free(bpArg);
        }
    }
}

// The vector glyph cache (VectorGlyphCacheType): GetGlyphShape_NoLock adds and
// removes entries; adding instantiates the rest.
// FUNCTION: 0x00973660 std::ghash_set<std::ghash_node<GFxFontCacheManagerImpl::VectorGlyphKey,GFxFontCacheManagerImpl::VectorGlyphShape *,GFxFontCacheManagerImpl::VectorGlyphKey> >::set_raw_capacity
// FUNCTION: 0x00973C70 std::ghash_set<std::ghash_node<GFxFontCacheManagerImpl::VectorGlyphKey,GFxFontCacheManagerImpl::VectorGlyphShape *,GFxFontCacheManagerImpl::VectorGlyphKey> >::add<std::ghash_node<GFxFontCacheManagerImpl::VectorGlyphKey,GFxFontCacheManagerImpl::VectorGlyphShape *,GFxFontCacheManagerImpl::VectorGlyphKey> >
// FUNCTION: 0x00974450 std::ghash_set<std::ghash_node<GFxFontCacheManagerImpl::VectorGlyphKey,GFxFontCacheManagerImpl::VectorGlyphShape *,GFxFontCacheManagerImpl::VectorGlyphKey> >::add<std::ghash_node<GFxFontCacheManagerImpl::VectorGlyphKey,GFxFontCacheManagerImpl::VectorGlyphShape *,GFxFontCacheManagerImpl::VectorGlyphKey>::node_ref>
// FUNCTION: 0x00974E10 std::ghash<GFxFontCacheManagerImpl::VectorGlyphKey,GFxFontCacheManagerImpl::VectorGlyphShape *,GFxFontCacheManagerImpl::VectorGlyphKey>::add
template void GFxFontCacheManagerImpl::VectorGlyphCacheType::add(const GFxFontCacheManagerImpl::VectorGlyphKey &,
                                                                 GFxFontCacheManagerImpl::VectorGlyphShape *const &);

// FUNCTION: 0x00974E70
void GFxFontCacheManagerImpl::InvalidateAll()
{
    GFxBatchPackage *bpVar = BatchPackageQueue.GetFirst();
    while (!BatchPackageQueue.IsNull(bpVar))
    {
        delete bpVar->Package;
        bpVar->Package = 0;
        bpVar = bpVar->pNext;
    }
#ifndef GFC_NO_GLYPH_CACHE
    Cache.RemoveAll();
#endif
    if (pRenderer && LockAllInFrame)
    {
        pRenderer->RemoveEventHandler(&FrameHandler);
        pRenderer = NULL;
    }
}

// FUNCTION: 0x00974FC0
void GFxFontCacheManagerImpl::setRenderer(GRenderer *renArg)
{
    if (pRenderer != renArg)
    {
        if (pRenderer)
            InvalidateAll();

        pRenderer = renArg;
        LockAllInFrame = false;

        GRenderer::RenderCaps capsVar;
        pRenderer->GetRenderCaps(&capsVar);
        if (capsVar.CapBits & (GRenderer::Cap_KeepVertexData | GRenderer::Cap_NoTexOverwrite))
        {
            LockAllInFrame = true;
            pRenderer->AddEventHandler(&FrameHandler);
        }
    }
}

// FUNCTION: 0x00975020
bool GFxFontCacheManagerImpl::VerifyBatchPackage(const GFxBatchPackage *bpArg, GFxDisplayContext &contextArg,
                                                 Float heightRatioArg)
{
    setRenderer(contextArg.GetRenderer());

    if (!bpArg || bpArg->Owner != this || !bpArg->Package || bpArg->Package->FailedGlyphs)
        return false;

#ifndef GFC_NO_GLYPH_CACHE

    const GFxBatchPackageData *bpdVar = bpArg->Package;

    UInt iVar;
    bool verifySizeVar = heightRatioArg != 0;
    for (iVar = 0; iVar < bpdVar->BatchVerifier.size(); ++iVar)
    {
        const GFxBatchPackageData::GlyphVerifier &gvVar = bpdVar->BatchVerifier[iVar];

        if (verifySizeVar && gvVar.pGlyph != 0)
        {
            UInt oldSizeVar = gvVar.GlyphParam.GetFontSize();
            if (oldSizeVar)
            {
                UInt newSizeVar = snapFontSizeToRamp(UInt(gvVar.FontSize * heightRatioArg + 0.5f));
                if (newSizeVar != oldSizeVar)
                    return false;
            }
        }
        if (gvVar.pGlyph && !Cache.VerifyGlyphAndSendBack(gvVar.GlyphParam, gvVar.pGlyph))
            return false;
    }
#else
    GUNUSED(heightRatioArg);
#endif

    return true;
}

// FUNCTION: 0x00975150
void GFxFontCacheManagerImpl::copyAndTransformShape(GFxShapeNoStyles *dstArg, const GFxShapeBase *srcArg,
                                                    GRectF *bboxArg, bool fauxBoldArg, bool fauxItalicArg)
{
    if (!srcArg)
        return;

    GFxPathPacker pathVar;
    Float fauxBoldWidthVar = FauxBoldRatio * 1024.0f;
    GPtr<GFxShapeNoStyles> fauxBoldShapeVar;
    if (fauxBoldArg)
    {
        fauxBoldShapeVar = *new GFxShapeNoStyles(ShapePageSize * 4);
        srcArg->MakeCompoundShape(&TmpShape1, 10.0f);
        TmpShape1.ScaleAndTranslate(1.0f, 1000.0f, 0.0f, 0.0f);
        Stroker.SetWidth(isOuterContourCW(TmpShape1) ? fauxBoldWidthVar : -fauxBoldWidthVar);
        Stroker.SetLineJoin(GStrokerTypes::MiterJoin);
        TmpShape2.RemoveAll();
        Stroker.GenerateContour(TmpShape1, -1, TmpShape2);
        UInt iVar, jVar;
        for (iVar = 0; iVar < TmpShape2.GetNumPaths(); ++iVar)
        {
            const GCompoundShape::SPath &path2Var = TmpShape2.GetPath(iVar);
            if (path2Var.GetNumVertices() > 2)
            {
                const GPointType &pVar = path2Var.GetVertex(0);
                pathVar.Reset();
                pathVar.SetFill0(1);
                pathVar.SetFill1(0);
                pathVar.SetMoveTo(SInt(pVar.x), SInt(pVar.y * 0.001f));
                for (jVar = 1; jVar < path2Var.GetNumVertices(); ++jVar)
                {
                    const GPointType &pVar = path2Var.GetVertex(jVar);
                    pathVar.LineToAbs(SInt(pVar.x), SInt(pVar.y * 0.001f));
                }
                fauxBoldShapeVar->AddPath(&pathVar);
            }
        }
        srcArg = fauxBoldShapeVar;
    }

    GPtr<GFxShapeBase::PathsIterator> pathsItVar = *srcArg->GetPathsIterator();
    GFxShapeBase::PathsIterator::StateInfo infoVar;

    GPointF p1Var, p2Var;

    while (pathsItVar->GetNext(&infoVar))
    {
        switch (infoVar.State)
        {
        case GFxShapeBase::PathsIterator::StateInfo::St_Setup: {
            Float axVar = infoVar.Setup.MoveX, ayVar = infoVar.Setup.MoveY;

            pathVar.Reset();
            pathVar.SetFill0(1);
            pathVar.SetFill1(0);

            p1Var.x = axVar;
            p1Var.y = ayVar;
            if (fauxItalicArg)
                p1Var = ItalicMtx.Transform(p1Var);
            pathVar.SetMoveTo(SInt(p1Var.x), SInt(p1Var.y));
        }
        break;
        case GFxShapeBase::PathsIterator::StateInfo::St_Edge:
            if (infoVar.Edge.Curve)
            {
                p1Var.x = infoVar.Edge.Cx;
                p1Var.y = infoVar.Edge.Cy;
                p2Var.x = infoVar.Edge.Ax;
                p2Var.y = infoVar.Edge.Ay;
                if (fauxItalicArg)
                {
                    p1Var = ItalicMtx.Transform(p1Var);
                    p2Var = ItalicMtx.Transform(p2Var);
                }
                pathVar.CurveToAbs(SInt(p1Var.x), SInt(p1Var.y), SInt(p2Var.x), SInt(p2Var.y));
            }
            else
            {
                p1Var.x = infoVar.Edge.Ax;
                p1Var.y = infoVar.Edge.Ay;
                if (fauxItalicArg)
                    p1Var = ItalicMtx.Transform(p1Var);
                pathVar.LineToAbs(SInt(p1Var.x), SInt(p1Var.y));
            }
            break;
        case GFxShapeBase::PathsIterator::StateInfo::St_NewPath:
        case GFxShapeBase::PathsIterator::StateInfo::St_NewShape:
            dstArg->AddPath(&pathVar);
            break;
        default:
            break;
        }
    }

    if (fauxBoldArg || fauxItalicArg)
    {
        dstArg->ComputeBound(bboxArg);
    }
}

// Retrieves a vector glyph and moves it to the front of the cache, evicting an
// unlocked glyph if needed.
// From src/ThirdParty_Scaleform/0x00975610_FUN_00975610.cpp
// FUNCTION: 0x00975610
GFxShapeCharacterDef *GFxFontCacheManagerImpl::GetGlyphShape_NoLock(GFxFontResource *fontArg, UInt indexArg,
                                                                    UInt sizeArg, bool fauxBoldArg, bool fauxItalicArg,
                                                                    GFxLog *logArg)
{
    if (!KnownFonts.get(fontArg))
    {
        KnownFonts.add(fontArg);
        fontArg->AddDisposeHandler(&FontDisposer);
    }

    if (!fontArg->HasNativeHinting() || !fontArg->IsHintedVectorGlyph(indexArg, sizeArg))
    {
        sizeArg = 0;
    }

    UInt flagsVar = (fauxBoldArg ? GFxFont::FF_Bold : 0) | (fauxItalicArg ? GFxFont::FF_Italic : 0);

    VectorGlyphShape **shapePtrVar = VectorGlyphCache.get(VectorGlyphKey(fontArg, indexArg, sizeArg, flagsVar));
    if (shapePtrVar)
    {
        VectorGlyphShapeList.SendToBack(*shapePtrVar);
        if (LockAllInFrame)
            (*shapePtrVar)->Flags |= VectorGlyphShape::LockGlyphFlag;
        (*shapePtrVar)->pShape->AddRef();
        return reinterpret_cast<GFxShapeCharacterDef *>((*shapePtrVar)->pShape);
    }

    GPtr<GFxShapeBase> srcShapePtrVar = *fontArg->GetGlyphShape(indexArg, sizeArg);
    if (!srcShapePtrVar)
        return 0;

    VectorGlyphShape *shapeVar;
    if (VectorGlyphCache.size() >= MaxVectorCacheSize)
    {
        shapeVar = VectorGlyphShapeList.GetFirst();
        if (shapeVar->Flags & VectorGlyphShape::LockGlyphFlag)
        {
            if (logArg && VectorCacheWarning)
                logArg->LogWarning("Warning: Increase vector glyph cache capacity - SetMaxVectorCacheSize().\n");
            VectorCacheWarning = false;
            return 0;
        }

        shapeVar->pShape->Release();
        VectorGlyphCache.remove(
            VectorGlyphKey(shapeVar->pFont, shapeVar->GlyphIndex, shapeVar->HintedGlyphSize, shapeVar->Flags));
        VectorGlyphShapeList.Remove(shapeVar);
        VectorGlyphShapeStorage.Free(shapeVar);
    }

    shapeVar = VectorGlyphShapeStorage.Allocate();
    shapeVar->pFont = fontArg;
    shapeVar->GlyphIndex = (UInt16)indexArg;
    shapeVar->HintedGlyphSize = (UInt8)sizeArg;
    shapeVar->Flags = (UInt8)flagsVar;
    shapeVar->pShape = new GFxShapeNoStyles(ShapePageSize);

    GRectF bboxVar;

    if (HintedGlyphSizeByte(srcShapePtrVar))
        srcShapePtrVar->ComputeBound(&bboxVar);
    else
        fontArg->GetGlyphBounds(indexArg, &bboxVar);

    copyAndTransformShape(shapeVar->pShape, srcShapePtrVar, &bboxVar, fauxBoldArg, fauxItalicArg);
    shapeVar->pShape->Bound = bboxVar;
    shapeVar->pShape->SetValidBoundsFlag(true);
    shapeVar->pShape->Flags2C |= 8;
    HintedGlyphSizeByte(shapeVar->pShape) = HintedGlyphSizeByte(srcShapePtrVar);

    VectorGlyphShapeList.PushBack(shapeVar);
    VectorGlyphCache.add(VectorGlyphKey(fontArg, indexArg, sizeArg, flagsVar), shapeVar);

    if (LockAllInFrame)
        shapeVar->Flags |= VectorGlyphShape::LockGlyphFlag;

    shapeVar->pShape->AddRef();
    return reinterpret_cast<GFxShapeCharacterDef *>(shapeVar->pShape);
}

// FUNCTION: 0x009759F0 GFxFontCacheManagerImpl::RemoveAll

const GRectF &GFxFontCacheManagerImpl::AdjustBounds(GRectF *boundsArg, bool fauxBoldArg, bool fauxItalicArg) const
{
    if (fauxBoldArg)
    {
        Float fauxBoldWidthVar = FauxBoldRatio * 1024.0f;
        boundsArg->Left -= fauxBoldWidthVar;
        boundsArg->Right += fauxBoldWidthVar;
    }
    if (fauxItalicArg)
    {
        GPointF p1Var, p2Var;
        p1Var.x = boundsArg->Left;
        p1Var.y = boundsArg->Top;
        p2Var.x = boundsArg->Right;
        p2Var.y = boundsArg->Bottom;
        p1Var = ItalicMtx.Transform(p1Var);
        p2Var = ItalicMtx.Transform(p2Var);
        boundsArg->Left = p1Var.x;
        boundsArg->Right = p2Var.x;
    }
    return *boundsArg;
}

// Collects glyph textures and builds clipped bitmap batches for text and shadows.
// FUNCTION: 0x00975B90
void GFxFontCacheManagerImpl::fillBatchPackage(GFxBatchPackageData *pdArg,
                                               const GFxTextLineBuffer::Iterator &linesIterArg,
                                               GFxDisplayContext &contextArg, const GPointF &lnOffsetArg,
                                               GFxLineBufferGeometry *geomArg,
                                               const GFxTextFieldParam &textFieldParamArg, UInt numGlyphsInBatchArg)
{

#ifdef GFC_NO_GLYPH_CACHE
    GUNUSED(geomArg);
#endif
    GFxFontResource *prevFontVar = NULL;

    if (textFieldParamArg.ShadowColor != 0)
        numGlyphsInBatchArg *= 2;

    pdArg->BatchVerifier.resize(0);
    pdArg->BatchVerifier.reserve(numGlyphsInBatchArg);

    pdArg->VectorRenderingRequired = false;
    pdArg->FailedGlyphs = false;

#ifndef GFC_NO_GLYPH_CACHE
    Matrix globalMatrixDirVar;
    Matrix globalMatrixInvVar;
    if (textFieldParamArg.TextParam.IsOptRead())
    {
        globalMatrixDirVar = geomArg->SourceTextMatrix;
        globalMatrixDirVar.Append(contextArg.ViewportMatrix);
        globalMatrixInvVar = globalMatrixDirVar;
        globalMatrixInvVar.Invert();
    }

    bool freeRotationVar = geomArg->SourceTextMatrix.IsFreeRotation();
#endif

    UInt pass;
    enum
    {
        PassShadow = 0,
        PassText = 1
    };
    UInt firstPass = PassText;
    UInt lastPass = PassText;

    if (textFieldParamArg.ShadowColor != 0)
    {
        firstPass = PassShadow;
        if (textFieldParamArg.ShadowParam.IsKnockOut() || textFieldParamArg.ShadowParam.IsHiddenObject())
        {
            lastPass = PassShadow;
        }
    }

    geomArg->BlurX = 0;
    geomArg->BlurY = 0;
    UInt layerVar;

    GFxTextLineBuffer::Iterator linesItVar;
    for (pass = firstPass; pass <= lastPass; ++pass)
    {

        layerVar = firstPass;
#ifndef GFC_NO_GLYPH_CACHE
        const GFxGlyphParam &textParamVar =
            (pass == PassText) ? textFieldParamArg.TextParam : textFieldParamArg.ShadowParam;

        if (Cache.GetMaxNumTextures() > 1)
            layerVar = pass;
#endif

        for (linesItVar = linesIterArg; linesItVar.IsVisible(); ++linesItVar)
        {
            GFxTextLineBuffer::Line &lineVar = *linesItVar;
            GFxTextLineBuffer::GlyphIterator glyphItVar = lineVar.Begin();
            for (; !glyphItVar.IsFinished(); ++glyphItVar)
            {
                GFxTextLineBuffer::GlyphEntry &glyphVar = glyphItVar.GetGlyph();

                if (pass == PassShadow)
                    glyphVar.ClearShadowInBatch();

                if (glyphVar.GetIndex() == ~0u)
                {
                    pdArg->VectorRenderingRequired = true;
                    continue;
                }

                if (glyphVar.IsCharInvisible())
                    continue;

                if (!glyphVar.IsInBatch() && pass == PassText)
                {
                    pdArg->VectorRenderingRequired = true;
                    continue;
                }

                GFxFontResource *resolvedFontVar = glyphItVar.GetFont();
                GASSERT(resolvedFontVar);

                if (resolvedFontVar != prevFontVar)
                {

                    prevFontVar = resolvedFontVar;
                    if (!KnownFonts.get(resolvedFontVar))
                    {
                        KnownFonts.add(resolvedFontVar);
                        resolvedFontVar->AddDisposeHandler(&FontDisposer);
                    }
                }

                GFxGlyphParam glyphParamVar;

                glyphParamVar.Clear();
                glyphParamVar.pFont = resolvedFontVar;
                glyphParamVar.GlyphIndex = UInt16(glyphVar.GetIndex());

                GFxBatchPackageData::GlyphVerifier gvVar;
                GPtr<GFxShapeNoStyles> shape;
                bool canUseRasterVar = false;

#ifndef GFC_NO_GLYPH_CACHE
                Float screenFontSizeVar = geomArg->HeightRatio * glyphVar.GetFontSize();
                if (screenFontSizeVar < 1)
                    screenFontSizeVar = 1;
                UInt snappedFontSizeVar = UInt(screenFontSizeVar + 0.5f);

                if (glyphParamVar.pFont->GetTextureGlyphData() == 0)
                {
                    canUseRasterVar =
                        textParamVar.IsOptRead() && textParamVar.GetBlurX() == 0 && textParamVar.GetBlurY() == 0 &&
                        pass == PassText &&
                        glyphParamVar.pFont->IsHintedRasterGlyph(glyphParamVar.GlyphIndex, glyphParamVar.FontSize);

                    GFxShapeCharacterDef *result =
                        GetGlyphShape_NoLock(glyphParamVar.pFont, glyphParamVar.GlyphIndex,
                                             (textParamVar.IsOptRead() && pass == PassText) ? snappedFontSizeVar : 0,
                                             glyphItVar.IsFauxBold(), glyphItVar.IsFauxItalic(), contextArg.pLog);
                    shape.GetRawRef() = reinterpret_cast<GFxShapeNoStyles *>(result);
                }

                if (shape)
                {
                    GRectF boundsVar;
                    const GFxShapeNoStyles *glyphShape = shape.GetPtr();
                    if (glyphShape->Flags2C & GFxShapeBase::Flags_ValidBounds)
                        boundsVar = glyphShape->Bound;
                    else
                        resolvedFontVar->GetGlyphBounds(glyphVar.GetIndex(), &boundsVar);

                    if (!textParamVar.IsOptRead())
                        snappedFontSizeVar = snapFontSizeToRamp(snappedFontSizeVar);

                    Float outlineVar = textParamVar.GetOutline() * screenFontSizeVar * GFx_OutlineRatio;
                    Float blurXVar = textParamVar.GetBlurX() + outlineVar;
                    Float blurYVar = textParamVar.GetBlurY() + outlineVar;
                    if (blurXVar > geomArg->BlurX)
                        geomArg->BlurX = blurXVar;
                    if (blurYVar > geomArg->BlurY)
                        geomArg->BlurY = blurYVar;

                    Cache.CalcGlyphParam(screenFontSizeVar, snappedFontSizeVar, geomArg->HeightRatio,
                                         boundsVar.Bottom - boundsVar.Top, textParamVar, &glyphParamVar,
                                         &gvVar.FontSize, &gvVar.GlyphScale);

                    if (textParamVar.IsOptRead() && glyphShape->HintedGlyphSize == 0 && !canUseRasterVar &&
                        textParamVar.BlurX == 0)
                    {
                        Float glyphWidthVar = (boundsVar.Right - boundsVar.Left) * glyphParamVar.FontSize / 1024.0f;
                        if (3 * glyphWidthVar < Cache.GetMaxGlyphHeight())
                        {
                            glyphParamVar.SetStretch(true);
                        }
                    }
                }
                else
                {
                    glyphParamVar.SetFontSize(snappedFontSizeVar);
                    glyphParamVar.Flags = textParamVar.Flags;
                    gvVar.FontSize = UInt16(snappedFontSizeVar * SubpixelSizeScale);
                    gvVar.GlyphScale = 256;
                }
#endif

                glyphParamVar.SetFauxBold(glyphItVar.IsFauxBold());
                glyphParamVar.SetFauxItalic(glyphItVar.IsFauxItalic());
                if (!resolveTextureGlyph(&gvVar, glyphParamVar, canUseRasterVar,
                                         reinterpret_cast<const GFxShapeCharacterDef *>(shape.GetPtr()), contextArg,
                                         true))
                    pdArg->FailedGlyphs = true;

                if (gvVar.pTexture)
                {
                    if (pass == PassShadow)
                        glyphVar.SetShadowInBatch();

                    pdArg->BatchVerifier.push_back(gvVar);

                    GFxBatchPackageData::BatchInfoKey bikVar(gvVar.pTexture, layerVar);
                    GFxBatchPackageData::BatchInfo *biVar = pdArg->BatchDesc.get(bikVar);
                    if (biVar == NULL)
                    {

                        GFxBatchPackageData::BatchInfo biPtrVar;
                        biPtrVar.Clear();
                        biPtrVar.pTexture = bikVar.pTexture;
                        biPtrVar.ImageUseCount = 1;
                        pdArg->BatchDesc.add(bikVar, biPtrVar);
                    }
                    else
                        ++biVar->ImageUseCount;
                }
                else
                {
                    if (pass == PassText)
                        glyphVar.ClearInBatch();

                    pdArg->VectorRenderingRequired = true;
                    geomArg->SetCheckPreciseScale();
                }
            }
        }
    }

    GFxBatchPackageData::BatchDescHash::iterator itVar = pdArg->BatchDesc.begin();
    UInt batchIndexVar;
    for (batchIndexVar = 0; itVar != pdArg->BatchDesc.end(); ++itVar)
    {
        itVar->second.Index = batchIndexVar;
        batchIndexVar += itVar->second.ImageUseCount;
    }

    pdArg->Batch.resize(0);
    pdArg->Batch.resize(pdArg->BatchVerifier.size());

    UInt gvIdxVar = 0;
    for (pass = firstPass; pass <= lastPass; ++pass)
    {
        layerVar = firstPass;

        GRectF visibleRectVar = geomArg->VisibleRect;
        if (pass == PassShadow && textFieldParamArg.ShadowColor.GetAlpha() != 0)
        {

            visibleRectVar.Left -= geomArg->BlurX * 20;
            visibleRectVar.Top -= geomArg->BlurY * 20;
            visibleRectVar.Right += geomArg->BlurX * 20;
            visibleRectVar.Bottom += geomArg->BlurY * 20;
            visibleRectVar.Left += (Float)textFieldParamArg.ShadowOffsetX;
            visibleRectVar.Top += (Float)textFieldParamArg.ShadowOffsetY;
            visibleRectVar.Right += (Float)textFieldParamArg.ShadowOffsetX;
            visibleRectVar.Bottom += (Float)textFieldParamArg.ShadowOffsetY;
        }

#ifndef GFC_NO_GLYPH_CACHE
        const GFxGlyphParam &textParamVar =
            (pass == PassText) ? textFieldParamArg.TextParam : textFieldParamArg.ShadowParam;

        if (Cache.GetMaxNumTextures() > 1)
            layerVar = pass;
#endif

        for (linesItVar = linesIterArg; linesItVar.IsVisible(); ++linesItVar)
        {
            GFxTextLineBuffer::Line &lineVar = *linesItVar;
            GPointF offsetVar = lineVar.GetOffset();

            offsetVar += lnOffsetArg;
            offsetVar.x -= Float(geomArg->HScrollOffset);
            offsetVar.y += lineVar.GetBaseLineOffset();
            SInt advanceVar = 0;

#ifndef GFC_NO_GLYPH_CACHE
            if (textParamVar.IsOptRead())
            {
                offsetVar = globalMatrixDirVar.Transform(offsetVar);
                offsetVar.x = floorf(offsetVar.x + 0.5f);
                offsetVar.y = floorf(offsetVar.y + 0.5f);
                offsetVar = globalMatrixInvVar.Transform(offsetVar);
            }
#endif
            GFxTextLineBuffer::GlyphIterator glyphItVar = lineVar.Begin(linesItVar.GetHighlighter());
            for (; !glyphItVar.IsFinished(); ++glyphItVar, offsetVar.x += advanceVar)
            {
                GFxTextLineBuffer::GlyphEntry &glyphVar = glyphItVar.GetGlyph();
                advanceVar = glyphVar.GetAdvance();

                if (glyphVar.GetIndex() == ~0u)
                {
                    pdArg->VectorRenderingRequired = true;
                    continue;
                }

                if (glyphVar.IsCharInvisible())
                    continue;

                if (pass == PassShadow)
                {
                    if (!glyphVar.IsShadowInBatch())
                        continue;
                }
                else
                {
                    if (!glyphVar.IsInBatch())
                    {
                        pdArg->VectorRenderingRequired = true;
                        continue;
                    }
                }

                GFxBatchPackageData::GlyphVerifier &gvVar = pdArg->BatchVerifier[gvIdxVar++];

                GFxBatchPackageData::BatchInfoKey bikVar(gvVar.pTexture, layerVar);
                GFxBatchPackageData::BatchInfo *biVar = pdArg->BatchDesc.get(bikVar);
                GASSERT(biVar != NULL);

                GFxBatchPackageData::BitmapDesc &bdVar = pdArg->Batch[biVar->Index + biVar->Count];
                Float scaleVar;

#ifndef GFC_NO_GLYPH_CACHE
                bool snapXVar = false;
                if (gvVar.pGlyph)
                {
                    if (!LockAllInFrame)
                        Cache.UnlockGlyph(gvVar.pGlyph);

                    const GPoint<SInt16> &oVar = gvVar.pGlyph->Origin;
                    const GFxGlyphRect &rVar = gvVar.pGlyph->Rect;

                    bdVar.TextureCoords.Left = (rVar.x + 1) * Cache.GetScaleU();
                    bdVar.TextureCoords.Top = (rVar.y + 1) * Cache.GetScaleV();
                    bdVar.TextureCoords.Right = bdVar.TextureCoords.Left + (rVar.w - 2) * Cache.GetScaleU();
                    bdVar.TextureCoords.Bottom = bdVar.TextureCoords.Top + (rVar.h - 2) * Cache.GetScaleV();

                    UInt stretchVar = gvVar.GlyphParam.GetStretch();
                    bdVar.Coords.Left = (rVar.x + 1 - oVar.x) * 20.0f / stretchVar;
                    bdVar.Coords.Top = (rVar.y + 1 - oVar.y) * 20.0f;
                    bdVar.Coords.Right = bdVar.Coords.Left + (rVar.w - 2) * 20.0f / stretchVar;
                    bdVar.Coords.Bottom = bdVar.Coords.Top + (rVar.h - 2) * 20.0f;
                    snapXVar = stretchVar == 1 && !freeRotationVar && gvVar.GlyphParam.BlurX == 0;

                    if (gvVar.GlyphParam.IsOptRead())
                    {
                        scaleVar = 1.0f / (Float(gvVar.GlyphScale) * geomArg->HeightRatio / 256.0f);
                    }
                    else
                    {
                        scaleVar = Float(glyphVar.GetFontSize() * SubpixelSizeScale) / Float(gvVar.FontSize);
                        snapXVar = false;
                    }

                    bdVar.Coords.Left *= scaleVar;
                    bdVar.Coords.Top *= scaleVar;
                    bdVar.Coords.Right *= scaleVar;
                    bdVar.Coords.Bottom *= scaleVar;

                    if (pass == PassShadow)
                    {
                        bdVar.Coords.Left += (Float)textFieldParamArg.ShadowOffsetX;
                        bdVar.Coords.Top += (Float)textFieldParamArg.ShadowOffsetY;
                        bdVar.Coords.Right += (Float)textFieldParamArg.ShadowOffsetX;
                        bdVar.Coords.Bottom += (Float)textFieldParamArg.ShadowOffsetY;
                    }
                    gvVar.FontSize = (UInt16)glyphVar.GetFontSize();
                }
                else
#endif
                {
                    const GFxTextureGlyphData *gdVar = gvVar.GlyphParam.pFont->GetTextureGlyphData();
                    const GFxTextureGlyph &tgVar = gdVar->GetTextureGlyph(glyphVar.GetIndex());

                    scaleVar = PixelsToTwips(glyphVar.GetFontSize()) / 1024.0f;
                    Float textureXScaleVar = gdVar->GetTextureGlyphScale() * scaleVar * gvVar.TextureWidth;
                    Float textureYScaleVar = gdVar->GetTextureGlyphScale() * scaleVar * gvVar.TextureHeight;
                    bdVar.Coords = tgVar.UvBounds;
                    bdVar.TextureCoords = tgVar.UvBounds;
                    bdVar.Coords -= tgVar.UvOrigin;
                    bdVar.Coords.Left *= textureXScaleVar;
                    bdVar.Coords.Top *= textureYScaleVar;
                    bdVar.Coords.Right *= textureXScaleVar;
                    bdVar.Coords.Bottom *= textureYScaleVar;
                }

                GPointF pVar(offsetVar);
#ifndef GFC_NO_GLYPH_CACHE
                if (snapXVar)
                {
                    pVar = globalMatrixDirVar.Transform(pVar);
                    pVar.x = floorf(pVar.x + 0.5f);
                    pVar = globalMatrixInvVar.Transform(pVar);
                }
#endif
                bdVar.Coords += pVar;
                bdVar.Color = (pass == PassText) ? glyphItVar.GetColor() : textFieldParamArg.ShadowColor;

                if (pass == PassText)
                {
                    GFx_ClipBitmapDesc(&bdVar, visibleRectVar);
                }
                else
                {
                    GFxBatchPackageData::BitmapDesc tmpVar = bdVar;
                    GFx_ClipBitmapDesc(&tmpVar, geomArg->VisibleRect);
                    if (tmpVar.Coords.Width() * 2 > bdVar.Coords.Width())
                    {
                        GFx_ClipBitmapDesc(&bdVar, visibleRectVar);
                    }
                    else
                    {
                        bdVar.Coords = geomArg->VisibleRect;
                        bdVar.Coords.Right = bdVar.Coords.Left;
                        bdVar.Coords.Bottom = bdVar.Coords.Top;
                        bdVar.TextureCoords.Right = bdVar.TextureCoords.Left;
                        bdVar.TextureCoords.Bottom = bdVar.TextureCoords.Top;
                    }
                }
                biVar->Count++;
            }
        }
    }
}

// FUNCTION: 0x00977660
GFxShapeCharacterDef *GFxFontCacheManagerImpl::GetGlyphShape(GFxFontResource *fontArg, UInt indexArg, UInt sizeArg,
                                                             bool fauxBoldArg, bool fauxItalicArg, GFxLog *logArg)
{

    GLock::Locker guardVar(&StateLock);
    return GetGlyphShape_NoLock(fontArg, indexArg, sizeArg, fauxBoldArg, fauxItalicArg, logArg);
}

// FUNCTION: 0x009776B0
GFxFontCacheManagerImpl::~GFxFontCacheManagerImpl()
{
    RemoveAll();
}

// From src/ThirdParty_Scaleform/0x009778A0_FUN_009778A0.cpp
// FUNCTION: 0x009778A0
GFxFontCacheManager::~GFxFontCacheManager()
{
    delete pCache;
}

// FUNCTION: 0x009738F0 std::garray_base<GFxBatchPackageData::GlyphVerifier,std::garray<GFxBatchPackageData::GlyphVerifier> >::~garray_base<GFxBatchPackageData::GlyphVerifier,std::garray<GFxBatchPackageData::GlyphVerifier> >
