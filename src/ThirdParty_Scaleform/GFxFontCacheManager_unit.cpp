// The original translation unit of the object 0x00000000..0xFFFFFFFF (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxFontCacheManager.h"
#include "gfx/GFxShapeCharacterDef.h"

GFxFontCacheManager::GFxFontCacheManager(const TextureConfig &configArg, bool enableDynamicCacheArg)
    : GFxState(State_FontCacheManager), DynamicCacheEnabled(enableDynamicCacheArg), MaxRasterScale(1),
      MaxVectorCacheSize(512), FauxItalicAngle(0.3f), FauxBoldRatio(0.055f), pCache(new GFxFontCacheManagerImpl())
{
    SetTextureConfig(configArg);
}

GFxFontCacheManager::~GFxFontCacheManager()
{
    delete pCache;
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

void GFxFontCacheManager::InitTextures(GRenderer *renArg)
{
    pCache->InitTextures(renArg);
}

#ifndef GFC_NO_GLYPH_CACHE

UInt GFxFontCacheManagerImpl::FontSizeRamp[] = {0,  0,  2,  4,  6,  8,  12,  16,  18,  22,  26,  32,  36,  40, 45,
                                                50, 56, 64, 72, 80, 90, 108, 128, 147, 168, 194, 222, 256, 0};

#endif

GFxFontCacheManagerImpl::~GFxFontCacheManagerImpl()
{
    RemoveAll();
}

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

void GFxFontCacheManagerImpl::Init(const GFxFontCacheManager::TextureConfig &configArg)
{
#ifndef GFC_NO_GLYPH_CACHE
    Cache.Init(configArg.TextureWidth, configArg.TextureHeight, configArg.MaxNumTextures, configArg.MaxSlotHeight,
               configArg.SlotPadding, configArg.TexUpdWidth, configArg.TexUpdHeight);
#else
    GUNUSED(configArg);
#endif
}

void GFxFontCacheManagerImpl::SetFauxItalicAngle(Float aArg)
{
    FauxItalicAngle = aArg;
    ItalicMtx = GMatrix2D::Shearing(0, -FauxItalicAngle);
}

inline UInt GFxFontCacheManagerImpl::snapFontSizeToRamp(UInt fontSizeArg) const
{
#ifndef GFC_NO_GLYPH_CACHE
    fontSizeArg = fontSizeArg + ((fontSizeArg + 3) >> 2);
    fontSizeArg = (fontSizeArg <= 255) ? FontSizeRamp[FontSizeMap[fontSizeArg] + 1] : 255;
#endif
    return fontSizeArg;
}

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

// FUNCTION: 0x00972590 GFxTextLineBuffer::GlyphEntry::GetAdvance

// FUNCTION: 0x00972E30 GFxGlyphRasterCache::VerifyGlyphAndSendBack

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

GFxShapeCharacterDef *GFxFontCacheManagerImpl::GetGlyphShape(GFxFontResource *fontArg, UInt indexArg, UInt sizeArg,
                                                             bool fauxBoldArg, bool fauxItalicArg, GFxLog *logArg)
{

    GLock::Locker guardVar(&StateLock);
    return GetGlyphShape_NoLock(fontArg, indexArg, sizeArg, fauxBoldArg, fauxItalicArg, logArg);
}

void GFxFontCacheManagerImpl::RenEventHandler::OnEvent(GRenderer *rendererArg,
                                                       GRenderer::EventHandler::EventType eventTypeArg)
{
    pSelf->UnlockAllGlyphs();
    if (eventTypeArg == GRenderer::EventHandler::Event_RendererReleased)
    {
        if (pSelf->pRenderer && pSelf->pRenderer == rendererArg)
        {
            pSelf->pRenderer->RemoveEventHandler(&pSelf->FrameHandler);
            pSelf->pRenderer = NULL;
        }
    }
}

void GFxFontCacheManagerImpl::InitTextures(GRenderer *renArg)
{
    setRenderer(renArg);
#ifndef GFC_NO_GLYPH_CACHE
    Cache.InitTextures(renArg);
#endif
}

// Force out-of-line emission of inline
// GFxTextLineBuffer::GlyphEntry::GetAdvance (previously triggered by
// fillBatchPackage).
static SInt (GFxTextLineBuffer::GlyphEntry::*volatile s_forceEmitGetAdvance)() const =
    &GFxTextLineBuffer::GlyphEntry::GetAdvance;

// FUNCTION: 0x009759F0 GFxFontCacheManagerImpl::RemoveAll
