// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS

#ifndef GFC_NO_GLYPH_CACHE
#include "gfx/GFxGlyphCache.h"
#include "gfx/GFxDisplayContext.h"
#include "gfx/GFxShape.h"
#include "gfx/GFxShapeCharacterDef.h"
#include "gfx/GFxFont.h"
#include "gfx/GFxFontResource.h"
#include "gfx/GFxShapeBase.h"
#include <string.h>

#endif
// FUNCTION: 0x009D78F0 std::ghash_set<std::ghash_node<GFxGlyphParam,GFxGlyphNode *,GFxGlyphParam>,std::ghash_node<GFxGlyphParam,GFxGlyphNode *,GFxGlyphParam>::node_hashf,std::ghash_node<GFxGlyphParam,GFxGlyphNode *,GFxGlyphParam>::node_althashf,std::ghashset_entry<std::ghash_node<GFxGlyphParam,GFxGlyphNode *,GFxGlyphParam>,std::ghash_node<GFxGlyphParam,GFxGlyphNode *,GFxGlyphParam>::node_hashf> >::clear

// FUNCTION: 0x009DC6F0 GFxGlyphScanlineFilter::GFxGlyphScanlineFilter

// FUNCTION: 0x009DC840 GFxTextureUpdatePacker::Allocate

// FUNCTION: 0x009DC8C0 GFxFontResource::GetLowerCaseTop

// FUNCTION: 0x009DC8F0 GFxFontResource::GetUpperCaseTop

#ifndef GFC_NO_GLYPH_CACHE
// FUNCTION: 0x009DC920
const GFxGlyphNode *GFxGlyphSlotQueue::findFontInSlot(GFxGlyphNode *glyphArg, const GFxFontResource *fontArg)
{
    if (glyphArg)
    {
        if (glyphArg->Param.pFont == fontArg)
            return glyphArg;

        const GFxGlyphNode *g2Var = findFontInSlot(glyphArg->pNext, fontArg);
        if (g2Var)
            return g2Var;

        return findFontInSlot(glyphArg->pNex2, fontArg);
    }
    return 0;
}

// FUNCTION: 0x009DC960
inline bool GFxGlyphRasterCache::initTextureIfRequired(GRenderer *renArg, UInt textureIdArg)
{
    TextureType *texVar = &Textures[textureIdArg];

    if (texVar->pTexture == 0)
    {
        texVar->pTexture = renArg->CreateTexture();
        if (texVar->pTexture == 0)
            return false;
        texVar->Handler.Bind(this, textureIdArg);
        texVar->pTexture->AddChangeHandler(&texVar->Handler);
        if (!texVar->pTexture->InitTexture(TextureWidth, TextureHeight, GImage::Image_A_8, 0))
        {
            return false;
        }
    }
    return true;
}

// FUNCTION: 0x009DC9D0
bool GFxGlyphRasterCache::RecreateTexture(UInt textureIdArg)
{
    TextureType *texVar = &Textures[textureIdArg];
    return texVar->pTexture->InitTexture(TextureWidth, TextureHeight, GImage::Image_A_8, 0);
}

// FUNCTION: 0x009DCA00
void GFxGlyphRasterCache::filterScanline(const UByte *srcArg, UByte *dstArg, UInt lenArg)
{
    UInt iVar;
    for (iVar = 2; iVar + 2 < lenArg; ++iVar)
    {
        ScanlineFilter.Filter(srcArg++, dstArg++);
    }
}

// FUNCTION: 0x009DCA80
void GFxGlyphRasterCache::strengthenImage(GImage &imgArg, UInt sxArg, UInt syArg, UInt wArg, UInt hArg, Float ratioArg,
                                          SInt biasArg)
{
    if (ratioArg != 1.0f)
    {
        UInt xVar, yVar;
        for (yVar = 0; yVar < hArg; ++yVar)
        {
            UInt8 *pVar = imgArg.GetScanline(syArg + yVar) + sxArg;
            for (xVar = 0; xVar < wArg; ++xVar)
            {
                SInt vVar = SInt((int(*pVar) - biasArg) * ratioArg + 0.5f) + biasArg;
                if (vVar < 0)
                    vVar = 0;
                if (vVar > 255)
                    vVar = 255;
                *pVar++ = UInt8(vVar);
            }
        }
    }
}

// FUNCTION: 0x009DCB10
void GFxGlyphRasterCache::CalcGlyphParam(Float originalFontSizeArg, UInt snappedFontSizeArg, Float heightRatioArg,
                                         Float glyphHeightArg, const GFxGlyphParam &textParamArg,
                                         GFxGlyphParam *glyphParamArg, UInt16 *subpixelSizeArg,
                                         UInt16 *glyphScaleArg) const
{
    glyphParamArg->SetFontSize(snappedFontSizeArg);
    glyphParamArg->Flags = textParamArg.Flags;
    glyphParamArg->BlurStrength = textParamArg.BlurStrength;
    *subpixelSizeArg = UInt16(snappedFontSizeArg * SubpixelSizeScale);

    Float kVar = Float(snappedFontSizeArg) / originalFontSizeArg;

    if (kVar < 1.0f)
        kVar = 1.0f;

    Float blurXVar = textParamArg.GetBlurX() * heightRatioArg * kVar;
    Float blurYVar = textParamArg.GetBlurY() * heightRatioArg * kVar;
    Float outlineVar = textParamArg.GetOutline() * snappedFontSizeArg * GFx_OutlineRatio;

    kVar = snappedFontSizeArg / 1024.0f;
    Float dVar = blurYVar + outlineVar;
    Float heightVar = glyphHeightArg * kVar + 2 * dVar;
    Float maxHeightVar = (Float)(GetMaxGlyphHeight() - 2);

    *glyphScaleArg = 256;

    if (heightVar > maxHeightVar)
    {
        kVar = Float(maxHeightVar) / Float(heightVar);
        *subpixelSizeArg = UInt16(*subpixelSizeArg * kVar);
        *glyphScaleArg = UInt16(kVar * 256.0f + 0.5f);
        blurXVar *= kVar;
        blurYVar *= kVar;
        outlineVar *= kVar;
        glyphParamArg->SetAutoFit(false);
    }

    if (blurXVar > GFxGlyphParam::GetMaxBlur())
        blurXVar = GFxGlyphParam::GetMaxBlur();

    if (blurYVar > GFxGlyphParam::GetMaxBlur())
        blurYVar = GFxGlyphParam::GetMaxBlur();

    if (outlineVar > GFxGlyphParam::GetMaxOutline())
        outlineVar = GFxGlyphParam::GetMaxOutline();

    if (outlineVar < GFxGlyphParam::GetMinOutline())
        outlineVar = GFxGlyphParam::GetMinOutline();

    glyphParamArg->SetBlurX(blurXVar);
    glyphParamArg->SetBlurY(blurYVar);
    glyphParamArg->SetOutline(outlineVar);

    if (!textParamArg.IsFineBlur() && !textParamArg.IsOptRead())
    {
        UInt intBlurYVar = UInt(glyphParamArg->GetBlurY() + 0.5f);
        if (intBlurYVar == 0 && glyphParamArg->BlurY)
            intBlurYVar = 1;
        if (Float(intBlurYVar) < blurYVar)
        {
            *subpixelSizeArg = UInt16(*subpixelSizeArg * intBlurYVar / blurYVar);
            *glyphScaleArg = UInt16(*glyphScaleArg * intBlurYVar / blurYVar);
        }
    }
}

// FUNCTION: 0x009DCF50 GFxGlyphRasterCache::TextureEventHandler::Recreate

// FUNCTION: 0x009DCF80
bool GFxGlyphSlotQueue::checkDistance(GFxGlyphDynaSlot *slotArg) const
{

    GFxGlyphDynaSlot *slot1Var = slotArg;
    GFxGlyphDynaSlot *slot2Var = slotArg;
    for (;;)
    {
        if (SlotQueue.IsNull(slot1Var))
            return true;

        if (SlotQueue.IsNull(slot2Var))
            break;

        slot1Var = GPodDList<GFxGlyphDynaSlot>::GetPrev(slot1Var);
        slot2Var = GPodDList<GFxGlyphDynaSlot>::GetNext(slot2Var);
    }
    return false;
}

// FUNCTION: 0x009DCFB0
void GFxGlyphSlotQueue::UnlockAllGlyphs()
{
    GFxGlyphDynaSlot *slotVar = SlotQueue.GetFirst();
    while (!SlotQueue.IsNull(slotVar))
    {
        slotVar->TextureId &= ~GFxGlyphDynaSlot::LockFlag;
        slotVar = GPodDList<GFxGlyphDynaSlot>::GetNext(slotVar);
    }
}

#endif
// FUNCTION: 0x009DCFD0
void GFxGlyphRasterCache::makeKnockOutCopy(const GImage &img, UInt sx, UInt sy, UInt w, UInt h)
{
    if (KnockOutCopy.GetPtr() == 0 || KnockOutCopy->Width < w || KnockOutCopy->Height < h)
        KnockOutCopy = *new GImage(GImageBase::Image_A_8, w + 16, h + 16);

    UInt y;
    for (y = 0; y < h; ++y)
    {
        const UInt8 *src = img.GetScanline(sy + y) + sx;
        UInt8 *dst = KnockOutCopy->GetScanline(y);
        memcpy(dst, src, w);
    }
}

#ifndef GFC_NO_GLYPH_CACHE
// FUNCTION: 0x009DD0A0
void GFxGlyphRasterCache::knockOut(GImage &imgArg, UInt sxArg, UInt syArg, UInt wArg, UInt hArg)
{
    if (KnockOutCopy.GetPtr() != 0)
    {
        UInt xVar, yVar;
        for (yVar = 0; yVar < hArg; ++yVar)
        {
            const UInt8 *srcVar = KnockOutCopy->GetScanline(yVar);
            UInt8 *dstVar = imgArg.GetScanline(syArg + yVar) + sxArg;
            for (xVar = 0; xVar < wArg; ++xVar)
            {
                UInt sVar = 255 - *srcVar++;
                UInt dVar = *dstVar;
                *dstVar++ = UInt8((sVar * dVar + 255) >> 8);
            }
        }
    }
}

#endif
// FUNCTION: 0x009DD130 GPodStructAllocator<GFxGlyphDynaSlot,127>::FreeAll

#ifndef GFC_NO_GLYPH_CACHE
// FUNCTION: 0x009DD170 GPodStructAllocator<GFxGlyphDynaSlot>::Allocate

#endif
// FUNCTION: 0x009DD1E0 GPodStructAllocator<GFxGlyphNode,127>::FreeAll

// FUNCTION: 0x009DD220 GPodStructAllocator<GFxGlyphNode,127>::Allocate

// FUNCTION: 0x009DD290 std::ghashset_entry<std::ghash_node<GFxGlyphParam,GFxGlyphNode *,GFxGlyphParam>,std::ghash_node<GFxGlyphParam,GFxGlyphNode *,GFxGlyphParam>::node_hashf>::ghashset_entry<std::ghash_node<GFxGlyphParam,GFxGlyphNode *,GFxGlyphParam>,std::ghash_node<GFxGlyphParam,GFxGlyphNode *,GFxGlyphParam>::node_hashf>

#ifndef GFC_NO_GLYPH_CACHE
// FUNCTION: 0x009DD2C0
GFxGlyphDynaSlot *GFxGlyphSlotQueue::initNewSlot(GFxGlyphBand *bandArg, UInt xArg, UInt wArg)
{

    GFxGlyphDynaSlot *slotVar = Slots.Allocate();
    GFxGlyphNode *glyphVar = Glyphs.Allocate();

    slotVar->pRoot = glyphVar;
    slotVar->pBand = bandArg;
    slotVar->TextureId = bandArg->TextureId;
    slotVar->x = UInt16(xArg);
    slotVar->w = UInt16(wArg);
    slotVar->Failures = 0;

    glyphVar->Param.Clear();
    glyphVar->pSlot = slotVar;
    glyphVar->pNext = 0;
    glyphVar->pNex2 = 0;
    glyphVar->Rect = GFxGlyphRect(slotVar->x, bandArg->y, slotVar->w, bandArg->h);
    glyphVar->Origin.x = 0;
    glyphVar->Origin.y = 0;
    return slotVar;
}

// FUNCTION: 0x009DD3C0 std::ghash_set<GFxGlyphParam,GFxGlyphNode>::set_raw_capacity

#endif
// FUNCTION: 0x009DD520 std::ghash_set<std::ghash_node<GFxGlyphParam,GFxGlyphNode *,GFxGlyphParam>,std::ghash_node<GFxGlyphParam,GFxGlyphNode *,GFxGlyphParam>::node_hashf,std::ghash_node<GFxGlyphParam,GFxGlyphNode *,GFxGlyphParam>::node_althashf,std::ghashset_entry<std::ghash_node<GFxGlyphParam,GFxGlyphNode *,GFxGlyphParam>,std::ghash_node<GFxGlyphParam,GFxGlyphNode *,GFxGlyphParam>::node_hashf> >::find_index_core<GFxGlyphParam>

#ifndef GFC_NO_GLYPH_CACHE
// FUNCTION: 0x009DD630
void GFxGlyphSlotQueue::RemoveAll()
{
    GlyphHTable.clear();
    SlotQueue.RemoveAll();
    ActiveSlots.RemoveAll();
    for (UInt bandNo = 0; bandNo < NumUsedBands; ++bandNo)
        Bands[bandNo].Slots.RemoveAll();

    Slots.FreeAll();
    Glyphs.FreeAll();

    SlotQueueSize = 0;
    NumUsedBands = 0;
}

// FUNCTION: 0x009DD6E0
void GFxGlyphSlotQueue::Init(UInt firstTextureArg, UInt numTexturesArg, UInt textureWidthArg, UInt textureHeightArg,
                             UInt maxSlotHeightArg)
{
    RemoveAll();
    FirstTexture = firstTextureArg;
    NumTextures = numTexturesArg;
    TextureWidth = textureWidthArg;
    TextureHeight = textureHeightArg;
    MaxSlotHeight = maxSlotHeightArg;
    NumBandsInTexture = textureHeightArg / maxSlotHeightArg;
    Bands.allocate(NumBandsInTexture * NumTextures);
}

// FUNCTION: 0x009DD760
void GFxGlyphSlotQueue::splitSlot(GFxGlyphDynaSlot *slotArg, UInt wArg)
{

    GFxGlyphDynaSlot *newSlotVar = initNewSlot(slotArg->pBand, slotArg->x + wArg, slotArg->w - wArg);
    slotArg->w = UInt16(wArg);
    slotArg->pRoot->Rect.w = UInt16(wArg);
    SlotQueue.PushFront(newSlotVar);
    SlotQueueSize++;
    slotArg->pBand->Slots.InsertAfter(slotArg, newSlotVar);
    ActiveSlots.PushFront(newSlotVar);
}

// FUNCTION: 0x009DD7E0
void GFxGlyphSlotQueue::splitGlyph(GFxGlyphDynaSlot *slotArg, bool leftArg, UInt wArg)
{
    GFxGlyphNode *rootVar = slotArg->pRoot;
    GFxGlyphDynaSlot *newSlotVar;
    UInt newWVar = rootVar->Rect.w - wArg;
    if (leftArg)
    {
        newSlotVar = initNewSlot(slotArg->pBand, rootVar->Rect.x, newWVar);
        slotArg->pBand->Slots.InsertBefore(slotArg, newSlotVar);
        slotArg->x = UInt16(slotArg->x + newWVar);
        rootVar->Rect.x = slotArg->x;
    }
    else
    {
        newSlotVar = initNewSlot(slotArg->pBand, rootVar->Rect.x + wArg, newWVar);
        slotArg->pBand->Slots.InsertAfter(slotArg, newSlotVar);
    }
    rootVar->Rect.w = UInt16(wArg);
    slotArg->w = UInt16(slotArg->w - newWVar);
    SlotQueue.PushFront(newSlotVar);
    SlotQueueSize++;
    ActiveSlots.PushFront(newSlotVar);
}

// FUNCTION: 0x009DD890
void GFxGlyphRasterCache::releaseAllTextures()
{
    for (UInt iVar = 0; iVar < MaxNumTextures; ++iVar)
    {
        if (Textures[iVar].pTexture)
        {
            Textures[iVar].pTexture->RemoveChangeHandler(&Textures[iVar].Handler);
            Textures[iVar].pTexture->Release();
            Textures[iVar].pTexture = 0;
        }
        Textures[iVar].NumGlyphsToUpdate = 0;
    }
}

static UInt16 const GFx_StackBlurMul[255] = {
    512, 512, 456, 512, 328, 456, 335, 512, 405, 328, 271, 456, 388, 335, 292, 512, 454, 405, 364, 328, 298, 271,
    496, 456, 420, 388, 360, 335, 312, 292, 273, 512, 482, 454, 428, 405, 383, 364, 345, 328, 312, 298, 284, 271,
    259, 496, 475, 456, 437, 420, 404, 388, 374, 360, 347, 335, 323, 312, 302, 292, 282, 273, 265, 512, 497, 482,
    468, 454, 441, 428, 417, 405, 394, 383, 373, 364, 354, 345, 337, 328, 320, 312, 305, 298, 291, 284, 278, 271,
    265, 259, 507, 496, 485, 475, 465, 456, 446, 437, 428, 420, 412, 404, 396, 388, 381, 374, 367, 360, 354, 347,
    341, 335, 329, 323, 318, 312, 307, 302, 297, 292, 287, 282, 278, 273, 269, 265, 261, 512, 505, 497, 489, 482,
    475, 468, 461, 454, 447, 441, 435, 428, 422, 417, 411, 405, 399, 394, 389, 383, 378, 373, 368, 364, 359, 354,
    350, 345, 341, 337, 332, 328, 324, 320, 316, 312, 309, 305, 301, 298, 294, 291, 287, 284, 281, 278, 274, 271,
    268, 265, 262, 259, 257, 507, 501, 496, 491, 485, 480, 475, 470, 465, 460, 456, 451, 446, 442, 437, 433, 428,
    424, 420, 416, 412, 408, 404, 400, 396, 392, 388, 385, 381, 377, 374, 370, 367, 363, 360, 357, 354, 350, 347,
    344, 341, 338, 335, 332, 329, 326, 323, 320, 318, 315, 312, 310, 307, 304, 302, 299, 297, 294, 292, 289, 287,
    285, 282, 280, 278, 275, 273, 271, 269, 267, 265, 263, 261, 259};

static UInt8 const GFx_StackBlurShr[255] = {
    9,  11, 12, 13, 13, 14, 14, 15, 15, 15, 15, 16, 16, 16, 16, 17, 17, 17, 17, 17, 17, 17, 18, 18, 18, 18, 18, 18, 18,
    18, 18, 19, 19, 19, 19, 19, 19, 19, 19, 19, 19, 19, 19, 19, 19, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20, 20,
    20, 20, 20, 20, 20, 21, 21, 21, 21, 21, 21, 21, 21, 21, 21, 21, 21, 21, 21, 21, 21, 21, 21, 21, 21, 21, 21, 21, 21,
    21, 21, 21, 22, 22, 22, 22, 22, 22, 22, 22, 22, 22, 22, 22, 22, 22, 22, 22, 22, 22, 22, 22, 22, 22, 22, 22, 22, 22,
    22, 22, 22, 22, 22, 22, 22, 22, 22, 22, 22, 23, 23, 23, 23, 23, 23, 23, 23, 23, 23, 23, 23, 23, 23, 23, 23, 23, 23,
    23, 23, 23, 23, 23, 23, 23, 23, 23, 23, 23, 23, 23, 23, 23, 23, 23, 23, 23, 23, 23, 23, 23, 23, 23, 23, 23, 23, 23,
    23, 23, 23, 23, 23, 23, 23, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24,
    24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24,
    24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24, 24};

// FUNCTION: 0x009DD8F0
void GFxGlyphRasterCache::stackBlur(GImage &imgArg, UInt sxArg, UInt syArg, UInt wArg, UInt hArg, UInt rxArg,
                                    UInt ryArg)
{
    UInt xVar, yVar, xpVar, ypVar, iVar;
    UInt stackPtrVar;
    UInt stackStartVar;

    const UInt8 *srcPixPtrVar;
    UInt8 *dstPixPtrVar;

    UInt ixVar;
    UInt stackPixVar;
    UInt sumVar;
    UInt sumInVar;
    UInt sumOutVar;

    UInt wmVar = wArg - 1;
    UInt hmVar = hArg - 1;

    UInt divVar;
    UInt mulSumVar;
    UInt shrSumVar;

    if (rxArg > 0)
    {
        if (rxArg > 254)
            rxArg = 254;
        divVar = rxArg * 2 + 1;
        mulSumVar = GFx_StackBlurMul[rxArg];
        shrSumVar = GFx_StackBlurShr[rxArg];
        BlurStack.allocate(divVar);

        for (yVar = 0; yVar < hArg; yVar++)
        {
            sumVar = sumInVar = sumOutVar = 0;

            srcPixPtrVar = imgArg.GetScanline(syArg + yVar) + sxArg;
            ixVar = *srcPixPtrVar;
            for (iVar = 0; iVar <= rxArg; iVar++)
            {
                BlurStack[iVar] = UInt8(ixVar);
                sumVar += ixVar * (iVar + 1);
                sumOutVar += ixVar;
            }
            for (iVar = 1; iVar <= rxArg; iVar++)
            {
                if (iVar <= wmVar)
                    ++srcPixPtrVar;
                ixVar = *srcPixPtrVar;
                BlurStack[iVar + rxArg] = UInt8(ixVar);
                sumVar += ixVar * (rxArg + 1 - iVar);
                sumInVar += ixVar;
            }

            stackPtrVar = rxArg;
            xpVar = rxArg;
            if (xpVar > wmVar)
                xpVar = wmVar;
            srcPixPtrVar = imgArg.GetScanline(syArg + yVar) + sxArg + xpVar;
            dstPixPtrVar = imgArg.GetScanline(syArg + yVar) + sxArg;
            for (xVar = 0; xVar < wArg; xVar++)
            {
                *dstPixPtrVar++ = UInt8((sumVar * mulSumVar) >> shrSumVar);

                sumVar -= sumOutVar;

                stackStartVar = stackPtrVar + divVar - rxArg;
                if (stackStartVar >= divVar)
                    stackStartVar -= divVar;
                sumOutVar -= BlurStack[stackStartVar];

                if (xpVar < wmVar)
                {
                    ++srcPixPtrVar;
                    ixVar = *srcPixPtrVar;
                    ++xpVar;
                }

                BlurStack[stackStartVar] = UInt8(ixVar);

                sumInVar += ixVar;
                sumVar += sumInVar;

                ++stackPtrVar;
                if (stackPtrVar >= divVar)
                    stackPtrVar = 0;
                stackPixVar = BlurStack[stackPtrVar];

                sumOutVar += stackPixVar;
                sumInVar -= stackPixVar;
            }
        }
    }
    if (ryArg > 0)
    {
        if (ryArg > 254)
            ryArg = 254;
        divVar = ryArg * 2 + 1;
        mulSumVar = GFx_StackBlurMul[ryArg];
        shrSumVar = GFx_StackBlurShr[ryArg];
        BlurStack.allocate(divVar);

        int strideVar = imgArg.Pitch;
        for (xVar = 0; xVar < wArg; xVar++)
        {
            sumVar = sumInVar = sumOutVar = 0;

            srcPixPtrVar = imgArg.GetScanline(syArg) + sxArg + xVar;
            ixVar = *srcPixPtrVar;
            for (iVar = 0; iVar <= ryArg; iVar++)
            {
                BlurStack[iVar] = UInt8(ixVar);
                sumVar += ixVar * (iVar + 1);
                sumOutVar += ixVar;
            }
            for (iVar = 1; iVar <= ryArg; iVar++)
            {
                if (iVar <= hmVar)
                    srcPixPtrVar += strideVar;
                ixVar = *srcPixPtrVar;
                BlurStack[iVar + ryArg] = UInt8(ixVar);
                sumVar += ixVar * (ryArg + 1 - iVar);
                sumInVar += ixVar;
            }

            stackPtrVar = ryArg;
            ypVar = ryArg;
            if (ypVar > hmVar)
                ypVar = hmVar;
            srcPixPtrVar = imgArg.GetScanline(syArg + ypVar) + sxArg + xVar;
            dstPixPtrVar = imgArg.GetScanline(syArg) + sxArg + xVar;
            for (yVar = 0; yVar < hArg; yVar++)
            {
                *dstPixPtrVar = UInt8((sumVar * mulSumVar) >> shrSumVar);
                dstPixPtrVar += strideVar;

                sumVar -= sumOutVar;

                stackStartVar = stackPtrVar + divVar - ryArg;
                if (stackStartVar >= divVar)
                    stackStartVar -= divVar;
                sumOutVar -= BlurStack[stackStartVar];

                if (ypVar < hmVar)
                {
                    srcPixPtrVar += strideVar;
                    ixVar = *srcPixPtrVar;
                    ++ypVar;
                }

                BlurStack[stackStartVar] = UInt8(ixVar);

                sumInVar += ixVar;
                sumVar += sumInVar;

                ++stackPtrVar;
                if (stackPtrVar >= divVar)
                    stackPtrVar = 0;
                stackPixVar = BlurStack[stackPtrVar];

                sumOutVar += stackPixVar;
                sumInVar -= stackPixVar;
            }
        }
    }
}

// FUNCTION: 0x009DDD80
void GFxGlyphRasterCache::UpdateTextures(GRenderer *renArg)
{
    UInt iVar, jVar;
    for (iVar = 0; iVar < MaxNumTextures; ++iVar)
    {
        TextureType &texVar = Textures[iVar];
        if (texVar.NumGlyphsToUpdate)
        {
            if (initTextureIfRequired(renArg, iVar))
            {
                RectsToUpdate.allocate(texVar.NumGlyphsToUpdate, 32);
                UInt numRectsVar = 0;
                for (jVar = 0; jVar < GlyphsToUpdate.size(); jVar++)
                {
                    if (GlyphsToUpdate[jVar].TextureId == iVar && numRectsVar < RectsToUpdate.size())
                    {
                        RectsToUpdate[numRectsVar++] = GlyphsToUpdate[jVar].Rect;
                    }
                }
                Textures[iVar].pTexture->Update(0, numRectsVar, &RectsToUpdate[0], TexUpdBuffer);
            }
            texVar.NumGlyphsToUpdate = 0;
        }
    }
    GlyphsToUpdate.removeAll();
    TexUpdPacker.Reset();
}

#endif
// FUNCTION: 0x009DDEF0 GFx_RecursiveBlur<GFxImgBlurWrapperX,GPodVector<float>,GPodVector<unsigned char>>

// FUNCTION: 0x009DE520 GFx_RecursiveBlur<GFxImgBlurWrapperY,GPodVector<float>,GPodVector<unsigned char>>

#ifndef GFC_NO_GLYPH_CACHE
// Not in the exe: nothing calls it there, so the linker dropped it (as it did
// its callers GFxFontCacheManager[Impl]::InitTextures).
void GFxGlyphRasterCache::InitTextures(GRenderer *renArg)
{
    for (UInt iVar = 0; iVar < MaxNumTextures; iVar++)
        initTextureIfRequired(renArg, iVar);
}

#endif
// FUNCTION: 0x009DEB40 std::ghash_set<GFxGlyphParam,GFxGlyphNode *>::remove_alt

// FUNCTION: 0x009DECC0 std::ghash_set<std::ghash_node<GFxGlyphParam,GFxGlyphNode *,GFxGlyphParam>,std::ghash_node<GFxGlyphParam,GFxGlyphNode *,GFxGlyphParam>::node_hashf,std::ghash_node<GFxGlyphParam,GFxGlyphNode *,GFxGlyphParam>::node_althashf,std::ghashset_entry<std::ghash_node<GFxGlyphParam,GFxGlyphNode *,GFxGlyphParam>,std::ghash_node<GFxGlyphParam,GFxGlyphNode *,GFxGlyphParam>::node_hashf> >::find_index_alt<GFxGlyphParam>

// FUNCTION: 0x009DED20 std::ghash_set<std::ghash_node<GFxGlyphParam,GFxGlyphNode *,GFxGlyphParam>,std::ghash_node<GFxGlyphParam,GFxGlyphNode *,GFxGlyphParam>::node_hashf,std::ghash_node<GFxGlyphParam,GFxGlyphNode *,GFxGlyphParam>::node_althashf,std::ghashset_entry<std::ghash_node<GFxGlyphParam,GFxGlyphNode *,GFxGlyphParam>,std::ghash_node<GFxGlyphParam,GFxGlyphNode *,GFxGlyphParam>::node_hashf> >::add<std::ghash_node<GFxGlyphParam,GFxGlyphNode *,GFxGlyphParam> >

#ifndef GFC_NO_GLYPH_CACHE
// FUNCTION: 0x009DEEE0
GFxGlyphSlotQueue::GFxGlyphSlotQueue()
    : MinSlotSpace(10), FirstTexture(0), NumTextures(0), TextureWidth(0), TextureHeight(0), MaxSlotHeight(0),
      NumBandsInTexture(0), SlotQueueSize(0), NumUsedBands(0)
{
}

class GFxImgBlurWrapperX
{
  public:
    GFxImgBlurWrapperX(GImage &imgArg, UInt xArg, UInt yArg, UInt wArg, UInt hArg)
        : Img(imgArg), Sx(xArg), Sy(yArg), W(wArg), H(hArg)
    {
    }

    UInt GetWidth() const
    {
        return W;
    }
    UInt GetHeight() const
    {
        return H;
    }
    UInt8 GetPixel(UInt xArg, UInt yArg) const
    {
        return Img.GetScanline(Sy + yArg)[Sx + xArg];
    }

    void CopySpanTo(UInt xArg, UInt yArg, UInt lenArg, const UInt8 *bufArg)
    {
        memcpy(Img.GetScanline(Sy + yArg) + Sx + xArg, bufArg, lenArg);
    }

  private:
    GFxImgBlurWrapperX(const GFxImgBlurWrapperX &);
    const GFxImgBlurWrapperX &operator=(const GFxImgBlurWrapperX &);
    GImage &Img;
    UInt Sx, Sy, W, H;
};

class GFxImgBlurWrapperY
{
  public:
    GFxImgBlurWrapperY(GImage &imgArg, UInt xArg, UInt yArg, UInt wArg, UInt hArg)
        : Img(imgArg), Sx(xArg), Sy(yArg), W(wArg), H(hArg)
    {
    }

    UInt GetWidth() const
    {
        return H;
    }
    UInt GetHeight() const
    {
        return W;
    }
    UInt8 GetPixel(UInt xArg, UInt yArg) const
    {
        return Img.GetScanline(Sy + xArg)[Sx + yArg];
    }

    void CopySpanTo(UInt xArg, UInt yArg, UInt lenArg, const UInt8 *bufArg)
    {
        UInt8 *pVar = Img.GetScanline(Sy + xArg) + Sx + yArg;
        do
        {
            *pVar = *bufArg++;
            pVar += Img.Pitch;
        } while (--lenArg);
    }

  private:
    GFxImgBlurWrapperY(const GFxImgBlurWrapperY &);
    const GFxImgBlurWrapperY &operator=(const GFxImgBlurWrapperY &);
    GImage &Img;
    UInt Sx, Sy, W, H;
};

template <class Img, class SumBuf, class ColorBuf>
void GFx_RecursiveBlur(Img &pic, Float spread, SumBuf &sumArr, ColorBuf &outArr)
{
    if (spread < 0.62f)
        spread = 0.62f;

    int srcW = pic.GetWidth();
    int srcH = pic.GetHeight();
    int padW = srcW + int(ceilf(spread));
    int col, row;

    if (padW < 3)
        return;

    Float sigma = spread * 0.5f;
    Float qv = (sigma < 2.5f) ? 3.97156f - 4.14554f * sqrtf(1 - 0.26891f * sigma) : 0.98711f * sigma - 0.96330f;

    Float qSq = qv * qv;
    Float qCu = qSq * qv;

    Float g0 = 1.0f / (1.578250f + 2.444130f * qv + 1.428100f * qSq + 0.422205f * qCu);

    Float g2 = 2.44413f * qv + 2.85619f * qSq + 1.26661f * qCu;

    Float g3 = -1.42810f * qSq + -1.26661f * qCu;

    Float g4 = 0.422205f * qCu;

    Float g1 = 1.0f - (g2 + g3 + g4) * g0;

    g2 *= g0;
    g3 *= g0;
    g4 *= g0;

    sumArr.allocate(2 * padW);
    outArr.allocate(padW);

    Float *fwd = &sumArr[0];
    Float *bwd = &sumArr[padW];

    for (row = 0; row < srcH; row++)
    {
        UInt8 px;
        px = pic.GetPixel(0, row);
        fwd[0] = g1 * px + g2 * px + g3 * px + g4 * px;
        px = pic.GetPixel(1, row);
        fwd[1] = g1 * px + g2 * fwd[0] + g3 * fwd[0] + g4 * fwd[0];
        px = pic.GetPixel(2, row);
        fwd[2] = g1 * px + g2 * fwd[1] + g3 * fwd[0] + g4 * fwd[0];

        for (col = 3; col < padW; ++col)
        {
            px = (col < srcW) ? pic.GetPixel(col, row) : 0;
            fwd[col] = g1 * px + g2 * fwd[col - 1] + g3 * fwd[col - 2] + g4 * fwd[col - 3];
        }

        bwd[padW - 1] = g1 * fwd[padW - 1] + g2 * fwd[padW - 1] + g3 * fwd[padW - 1] + g4 * fwd[padW - 1];
        bwd[padW - 2] = g1 * fwd[padW - 2] + g2 * bwd[padW - 1] + g3 * bwd[padW - 1] + g4 * bwd[padW - 1];
        bwd[padW - 3] = g1 * fwd[padW - 3] + g2 * bwd[padW - 2] + g3 * bwd[padW - 1] + g4 * bwd[padW - 1];
        outArr[padW - 1] = UInt8(bwd[padW - 1] + 0.5f);
        outArr[padW - 2] = UInt8(bwd[padW - 2] + 0.5f);
        outArr[padW - 3] = UInt8(bwd[padW - 3] + 0.5f);

        for (col = padW - 4; col >= 0; --col)
        {
            bwd[col] = g1 * fwd[col] + g2 * bwd[col + 1] + g3 * bwd[col + 2] + g4 * bwd[col + 3];
            outArr[col] = UInt8(bwd[col] + 0.5f);
        }
        pic.CopySpanTo(0, row, srcW, &outArr[0]);
    }
}

// FUNCTION: 0x009DEF50
void GFxGlyphRasterCache::RemoveAll()
{
    releaseAllTextures();
    GlyphsToUpdate.removeAll();
    RectsToUpdate.removeAll();
    TexUpdPacker.Reset();
    SlotQueue.RemoveAll();
}

// FUNCTION: 0x009DEF80
void GFxGlyphRasterCache::Init(UInt texWidth, UInt texHeight, UInt maxNumTextures, UInt maxSlotHeight, UInt slotPadding,
                               UInt texUpdWidth, UInt texUpdHeight)
{
    RemoveAll();

    // Each texture side becomes the next power of two, never below 64.
    UInt restW = texWidth < 64 ? 63 : texWidth - 1;
    UInt restH = texHeight < 64 ? 63 : texHeight - 1;
    UInt bitsW = 0;
    UInt bitsH = 0;
    while (restW)
    {
        bitsW++;
        restW >>= 1;
    }
    while (restH)
    {
        bitsH++;
        restH >>= 1;
    }
    if (maxNumTextures > TexturePoolSize)
        maxNumTextures = TexturePoolSize;

    TextureWidth = 1 << bitsW;
    TextureHeight = 1 << bitsH;
    MaxNumTextures = maxNumTextures;
    MaxSlotHeight = maxSlotHeight;
    SlotPadding = slotPadding;
    ScaleU = 1.0f / (Float)TextureWidth;
    ScaleV = 1.0f / (Float)TextureHeight;

    // The update buffer rows are padded to a multiple of four bytes.
    TexUpdBuffer = *new GImage(GImageBase::Image_A_8, (texUpdWidth + 3) & ~3, texUpdHeight);
    TexUpdPacker = GFxTextureUpdatePacker(texUpdWidth, texUpdHeight);
    SlotQueue.Init(0, maxNumTextures, texWidth, texHeight, maxSlotHeight);
}

// FUNCTION: 0x009DF0D0
void GFxGlyphRasterCache::recursiveBlur(GImage &imgArg, UInt sxArg, UInt syArg, UInt wArg, UInt hArg, Float rxArg,
                                        Float ryArg)
{
    GFxImgBlurWrapperX imgWXVar(imgArg, sxArg, syArg, wArg, hArg);
    GFx_RecursiveBlur(imgWXVar, rxArg, BlurSum, BlurStack);
    GFxImgBlurWrapperY imgWYVar(imgArg, sxArg, syArg, wArg, hArg);
    GFx_RecursiveBlur(imgWYVar, ryArg, BlurSum, BlurStack);
}

// FUNCTION: 0x009DF170 GPodStructAllocator<GFxGlyphNode>::Clone

#endif
// FUNCTION: 0x009DF1C0 std::ghash_set<std::ghash_node<GFxGlyphParam,GFxGlyphNode *,GFxGlyphParam>,std::ghash_node<GFxGlyphParam,GFxGlyphNode *,GFxGlyphParam>::node_hashf,std::ghash_node<GFxGlyphParam,GFxGlyphNode *,GFxGlyphParam>::node_althashf,std::ghashset_entry<std::ghash_node<GFxGlyphParam,GFxGlyphNode *,GFxGlyphParam>,std::ghash_node<GFxGlyphParam,GFxGlyphNode *,GFxGlyphParam>::node_hashf> >::add<std::ghash_node<GFxGlyphParam,GFxGlyphNode *,GFxGlyphParam>::node_ref>

#ifndef GFC_NO_GLYPH_CACHE
// FUNCTION: 0x009DF380
GFxGlyphNode *GFxGlyphSlotQueue::packGlyph(UInt wArg, UInt hArg, GFxGlyphNode *glyphArg)
{

    if (glyphArg->Param.pFont)
    {
        GFxGlyphNode *newGlyphVar = 0;
        if (glyphArg->pNext)
            newGlyphVar = packGlyph(wArg, hArg, glyphArg->pNext);

        if (newGlyphVar)
            return newGlyphVar;

        if (glyphArg->pNex2)
            newGlyphVar = packGlyph(wArg, hArg, glyphArg->pNex2);

        return newGlyphVar;
    }

    if (wArg <= glyphArg->Rect.w && hArg <= glyphArg->Rect.h)
    {
        UInt dwVar = glyphArg->Rect.w - wArg;
        UInt dhVar = glyphArg->Rect.h - hArg;

        if (dwVar >= MinSlotSpace || dhVar >= MinSlotSpace)
        {
            if (dwVar > dhVar)
            {
                glyphArg->pNext = Glyphs.Clone(*glyphArg);
                glyphArg->pNext->Rect.x = UInt16(glyphArg->Rect.x + wArg);
                glyphArg->pNext->Rect.w = UInt16(dwVar);
                if (dhVar >= MinSlotSpace)
                {
                    glyphArg->pNex2 = Glyphs.Clone(*glyphArg);
                    glyphArg->pNex2->pNext = 0;
                    glyphArg->pNex2->Rect.y = UInt16(glyphArg->Rect.y + hArg);
                    glyphArg->pNex2->Rect.h = UInt16(dhVar);
                    glyphArg->pNex2->Rect.w = UInt16(wArg);
                }
            }
            else
            {
                glyphArg->pNext = Glyphs.Clone(*glyphArg);
                glyphArg->pNext->Rect.y = UInt16(glyphArg->Rect.y + hArg);
                glyphArg->pNext->Rect.h = UInt16(dhVar);
                if (dwVar >= MinSlotSpace)
                {
                    glyphArg->pNex2 = Glyphs.Clone(*glyphArg);
                    glyphArg->pNex2->pNext = 0;
                    glyphArg->pNex2->Rect.x = UInt16(glyphArg->Rect.x + wArg);
                    glyphArg->pNex2->Rect.w = UInt16(dwVar);
                    glyphArg->pNex2->Rect.h = UInt16(hArg);
                }
            }
        }
        glyphArg->Rect.w = UInt16(wArg);
        glyphArg->Rect.h = UInt16(hArg);
        return glyphArg;
    }
    return 0;
}

// FUNCTION: 0x009DF4E0
inline GFxGlyphNode *GFxGlyphSlotQueue::packGlyph(UInt wArg, UInt hArg, GFxGlyphDynaSlot *slotArg)
{

    GFxGlyphNode *glyphVar = slotArg->pRoot;
    if (glyphVar->Param.pFont == 0 && slotArg->w > 2 * wArg)
    {
        if (glyphVar->pNext == 0 && glyphVar->pNex2 == 0)
        {
            splitSlot(slotArg, wArg);
        }
        else if (glyphVar->pNex2 == 0 && glyphVar->Rect.h == slotArg->pBand->h && glyphVar->Rect.w > 2 * wArg)
        {

            bool leftVar = glyphVar->Rect.x == slotArg->x;
            bool rightVar = glyphVar->Rect.x + glyphVar->Rect.w == slotArg->x + slotArg->w;
            if (leftVar != rightVar)
                splitGlyph(slotArg, leftVar, wArg);
        }
    }

    glyphVar = packGlyph(wArg, hArg, slotArg->pRoot);
    if (glyphVar == 0)
        slotArg->Failures++;

    if (slotArg->Failures > MaxSlotFailures)
    {
        ActiveSlots.Remove(slotArg);
        slotArg->TextureId |= GFxGlyphDynaSlot::FullFlag;
    }
    else if (slotArg->Failures && glyphVar)
        slotArg->Failures--;

    return glyphVar;
}

// FUNCTION: 0x009DF5D0
GFxGlyphNode *GFxGlyphSlotQueue::findSpaceInSlots(UInt wArg, UInt hArg)
{

    GFxGlyphDynaSlot *slotVar = ActiveSlots.GetFirst();
    while (!ActiveSlots.IsNull(slotVar))
    {
        GFxGlyphDynaSlot *nextVar = ActiveSlotsType::GetNext(slotVar);
        GFxGlyphNode *glyphVar = packGlyph(wArg, hArg, slotVar);
        if (glyphVar)
            return glyphVar;
        slotVar = nextVar;
    }

    return 0;
}

// FUNCTION: 0x009DF610
GFxGlyphNode *GFxGlyphSlotQueue::allocateNewSlot(UInt wArg, UInt hArg)
{

    if (NumUsedBands == 0 || Bands[NumUsedBands - 1].RightSpace < wArg)
    {
        if (NumUsedBands < Bands.size())
        {
            UInt bandInTextureVar = NumUsedBands % NumBandsInTexture;
            GFxGlyphBand &bandVar = Bands[NumUsedBands];

            bandVar.TextureId = UInt16(FirstTexture + NumUsedBands / NumBandsInTexture);
            bandVar.y = UInt16(bandInTextureVar * MaxSlotHeight);
            bandVar.h = UInt16((bandInTextureVar + 1 == NumBandsInTexture) ? TextureHeight - bandVar.y : MaxSlotHeight);
            bandVar.RightSpace = UInt16(TextureWidth);
            bandVar.Slots.RemoveAll();
            ++NumUsedBands;
        }
    }

    GFxGlyphBand &bandVar = Bands[NumUsedBands - 1];
    if (wArg <= bandVar.RightSpace)
    {
        UInt dwVar = bandVar.RightSpace - wArg;
        UInt wsVar = (dwVar < wArg) ? bandVar.RightSpace : wArg;

        GFxGlyphDynaSlot *slotVar = initNewSlot(&bandVar, TextureWidth - bandVar.RightSpace, wsVar);

        bandVar.RightSpace = UInt16(bandVar.RightSpace - slotVar->w);
        SlotQueue.PushBack(slotVar);
        SlotQueueSize++;
        bandVar.Slots.PushBack(slotVar);
        ActiveSlots.PushFront(slotVar);
        return packGlyph(wArg, hArg, slotVar);
    }
    return 0;
}

// FUNCTION: 0x009DF730
void GFxGlyphSlotQueue::releaseGlyphTree(GFxGlyphNode *glyphArg)
{

    if (glyphArg)
    {
        releaseGlyphTree(glyphArg->pNext);
        releaseGlyphTree(glyphArg->pNex2);
        if (glyphArg->Param.pFont)
            GlyphHTable.remove(glyphArg->Param);
        glyphArg->Param.pFont = 0;
        Glyphs.Free(glyphArg);
    }
}

// FUNCTION: 0x009DF780
void GFxGlyphSlotQueue::releaseSlot(GFxGlyphDynaSlot *slotArg)
{

    releaseGlyphTree(slotArg->pRoot->pNext);
    releaseGlyphTree(slotArg->pRoot->pNex2);

    if (slotArg->pRoot->Param.pFont)
        GlyphHTable.remove(slotArg->pRoot->Param);

    GFxGlyphBand *bandVar = slotArg->pBand;
    if (bandVar->RightSpace && bandVar->Slots.IsLast(slotArg))
    {

        slotArg->w = UInt16(slotArg->w + bandVar->RightSpace);
        bandVar->RightSpace = 0;
    }

    slotArg->pRoot->Param.pFont = 0;
    slotArg->pRoot->Rect = GFxGlyphRect(slotArg->x, slotArg->pBand->y, slotArg->w, slotArg->pBand->h);
    slotArg->pRoot->pNext = 0;
    slotArg->pRoot->pNex2 = 0;
    slotArg->Failures = 0;
    if (slotArg->TextureId & GFxGlyphDynaSlot::FullFlag)
    {
        slotArg->TextureId &= ~GFxGlyphDynaSlot::FullFlag;
        ActiveSlots.PushFront(slotArg);
    }
}

// FUNCTION: 0x009DF860
void GFxGlyphSlotQueue::mergeSlots(GFxGlyphDynaSlot *fromArg, GFxGlyphDynaSlot *toArg, UInt wArg)
{

    GFxGlyphDynaSlot *slotVar = fromArg;
    GFxGlyphBand *bandVar = slotVar->pBand;
    for (;;)
    {
        GFxGlyphDynaSlot *nextVar = GPodDList2<GFxGlyphDynaSlot, GFxGlyphDynaSlot_Band>::GetNext(slotVar);
        releaseSlot(slotVar);
        if (slotVar != fromArg)
        {
            Glyphs.Free(slotVar->pRoot);
            SlotQueue.Remove(slotVar);
            SlotQueueSize--;
            if ((slotVar->TextureId & GFxGlyphDynaSlot::FullFlag) == 0)
            {
                ActiveSlots.Remove(slotVar);
            }
            bandVar->Slots.Remove(slotVar);
            Slots.Free(slotVar);
        }
        if (slotVar == toArg)
            break;
        slotVar = nextVar;
    }
    fromArg->w = UInt16(wArg);
    fromArg->pRoot->Rect.w = UInt16(wArg);
    SlotQueue.BringToFront(fromArg);
}

// FUNCTION: 0x009DF920
GFxGlyphDynaSlot *GFxGlyphSlotQueue::mergeSlotWithNeighbor(GFxGlyphDynaSlot *slotArg)
{

    GFxGlyphBand *bandVar = slotArg->pBand;
    GFxGlyphDynaSlot *targetVar = GPodDList2<GFxGlyphDynaSlot, GFxGlyphDynaSlot_Band>::GetNext(slotArg);
    bool toRightVar = true;
    if (bandVar->Slots.IsNull(targetVar))
    {
        targetVar = GPodDList2<GFxGlyphDynaSlot, GFxGlyphDynaSlot_Band>::GetPrev(slotArg);
        toRightVar = false;
    }

    if (!bandVar->Slots.IsNull(targetVar))
    {
        GFxGlyphNode *slotGlyphVar = slotArg->pRoot;
        GFxGlyphNode *targetGlyphVar = targetVar->pRoot;
        releaseSlot(slotArg);
        UInt xVar = slotArg->x;
        UInt wVar = slotArg->w;
        SlotQueue.Remove(slotArg);
        SlotQueueSize--;
        if ((slotArg->TextureId & GFxGlyphDynaSlot::FullFlag) == 0)
        {
            ActiveSlots.Remove(slotArg);
        }
        bandVar->Slots.Remove(slotArg);
        Slots.Free(slotArg);

        bool mergeRectVar = false;
        if (targetGlyphVar->Param.pFont == 0 && targetGlyphVar->pNex2 == 0 && targetGlyphVar->Rect.h == bandVar->h)
        {
            mergeRectVar = toRightVar ? (xVar + wVar == UInt(targetGlyphVar->Rect.x))
                                      : (UInt(targetGlyphVar->Rect.x + targetGlyphVar->Rect.w) == xVar);
        }
        if (mergeRectVar)
        {
            Glyphs.Free(slotGlyphVar);
            if (toRightVar)
                targetGlyphVar->Rect.x = UInt16(xVar);
            targetGlyphVar->Rect.w = UInt16(targetGlyphVar->Rect.w + wVar);
        }
        else
        {
            slotGlyphVar->pNext = targetGlyphVar;
            slotGlyphVar->pNex2 = 0;
            slotGlyphVar->pSlot = targetVar;
            slotGlyphVar->Rect = GFxGlyphRect(xVar, bandVar->y, wVar, bandVar->h);
            targetVar->pRoot = slotGlyphVar;
        }

        if (toRightVar)
            targetVar->x = UInt16(xVar);
        targetVar->w = UInt16(targetVar->w + wVar);

        if (targetVar->TextureId & GFxGlyphDynaSlot::FullFlag)
        {
            targetVar->Failures = 0;
            targetVar->TextureId &= ~GFxGlyphDynaSlot::FullFlag;
            ActiveSlots.PushFront(targetVar);
        }
        return targetVar;
    }
    return 0;
}

// FUNCTION: 0x009DFAC0
GFxGlyphNode *GFxGlyphSlotQueue::extrudeOldSlot(UInt wArg, UInt hArg)
{

    GFxGlyphDynaSlot *slotVar = SlotQueue.GetFirst();
    UInt iVar;
    UInt queueLimitVar = SlotQueueSize / 2;
    for (iVar = 0; iVar <= queueLimitVar && !SlotQueue.IsNull(slotVar); ++iVar)
    {
        if ((slotVar->TextureId & GFxGlyphDynaSlot::LockFlag) == 0)
        {
            if (UInt(slotVar->w) >= wArg)
            {
                releaseSlot(slotVar);
                return packGlyph(wArg, hArg, slotVar);
            }
            else
            {

                GFxGlyphDynaSlot *mergedWithVar = mergeSlotWithNeighbor(slotVar);
                if (mergedWithVar)
                {
                    if (mergedWithVar->pRoot->Rect.w >= wArg)
                    {
                        return packGlyph(wArg, hArg, mergedWithVar);
                    }
                    break;
                }
            }
        }
        slotVar = GPodDList<GFxGlyphDynaSlot>::GetNext(slotVar);
    }

    slotVar = SlotQueue.GetFirst();
    while (!SlotQueue.IsNull(slotVar))
    {
        if ((slotVar->TextureId & GFxGlyphDynaSlot::LockFlag) == 0)
        {
            UInt w2Var = 0;
            GFxGlyphDynaSlot *toVar = slotVar;
            GFxGlyphBand *bandVar = slotVar->pBand;
            while (!bandVar->Slots.IsNull(toVar) && (toVar->TextureId & GFxGlyphDynaSlot::LockFlag) == 0)
            {
                if (toVar != slotVar && !checkDistance(toVar))
                    break;

                if (toVar->w >= wArg)
                {
                    releaseSlot(toVar);
                    return packGlyph(wArg, hArg, toVar);
                }

                w2Var += toVar->w;

                if (bandVar->RightSpace && bandVar->Slots.IsLast(toVar) && w2Var + bandVar->RightSpace >= wArg)
                {
                    w2Var += bandVar->RightSpace;
                    bandVar->RightSpace = 0;
                }

                if (w2Var >= wArg)
                {
                    mergeSlots(slotVar, toVar, w2Var);
                    return packGlyph(wArg, hArg, slotVar);
                }
                toVar = GPodDList2<GFxGlyphDynaSlot, GFxGlyphDynaSlot_Band>::GetNext(toVar);
            }
        }
        slotVar = GPodDList<GFxGlyphDynaSlot>::GetNext(slotVar);
    }

    return 0;
}

// FUNCTION: 0x009DFC50
void GFxGlyphSlotQueue::CleanUpTexture(UInt textureIdArg)
{
    GFxGlyphDynaSlot *slotVar = SlotQueue.GetFirst();
    while (!SlotQueue.IsNull(slotVar))
    {
        GFxGlyphDynaSlot *nextVar = GPodDList<GFxGlyphDynaSlot>::GetNext(slotVar);
        if (UInt(slotVar->TextureId & ~GFxGlyphDynaSlot::Mask) == textureIdArg)
        {
            releaseSlot(slotVar);
            SlotQueue.BringToFront(slotVar);
        }
        slotVar = nextVar;
    }
}

// FUNCTION: 0x009DFCB0
void GFxGlyphSlotQueue::CleanUpFont(const GFxFontResource *fontArg)
{
    GFxGlyphDynaSlot *slotVar = SlotQueue.GetFirst();
    while (!SlotQueue.IsNull(slotVar))
    {
        GFxGlyphDynaSlot *nextVar = GPodDList<GFxGlyphDynaSlot>::GetNext(slotVar);
        if (findFontInSlot(slotVar->pRoot, fontArg))
        {
            releaseSlot(slotVar);
            SlotQueue.BringToFront(slotVar);
        }
        slotVar = nextVar;
    }
}

// FUNCTION: 0x009DFD10
GFxGlyphRasterCache::GFxGlyphRasterCache()
    : TextureWidth(0), TextureHeight(0), MaxNumTextures(0), MaxSlotHeight(0), SlotPadding(0), ScaleU(0), ScaleV(0),
      TexUpdPacker(0, 0), ScanlineFilter(0.5f, 2.0f / 9.0f, 1.0f / 19.0f)
{
    for (UInt iVar = 0; iVar < TexturePoolSize; ++iVar)
    {
        Textures[iVar].pTexture = 0;
        Textures[iVar].NumGlyphsToUpdate = 0;
    }
}

#endif
// FUNCTION: 0x009DFED0
GFxGlyphRasterCache::~GFxGlyphRasterCache()
{
    RemoveAll();
}

#ifndef GFC_NO_GLYPH_CACHE
// FUNCTION: 0x009E0030
void GFxGlyphRasterCache::CleanUpTexture(UInt textureIdArg, bool releaseArg)
{
    SlotQueue.CleanUpTexture(textureIdArg);
    UInt iVar, jVar;
    for (iVar = jVar = 0; iVar < GlyphsToUpdate.size(); iVar++)
    {
        if (GlyphsToUpdate[iVar].TextureId != textureIdArg)
            GlyphsToUpdate[jVar++] = GlyphsToUpdate[iVar];
    }
    Textures[textureIdArg].NumGlyphsToUpdate = 0;
    if (releaseArg)
    {
        Textures[textureIdArg].pTexture->RemoveChangeHandler(&Textures[textureIdArg].Handler);
        Textures[textureIdArg].pTexture->Release();
        Textures[textureIdArg].pTexture = 0;
    }
}

// FUNCTION: 0x009E0150
void GFxGlyphRasterCache::CleanUpFont(const GFxFontResource *fontArg)
{
    SlotQueue.CleanUpFont(fontArg);
}

#endif
// FUNCTION: 0x009E0160 std::ghash<GFxGlyphParam,GFxGlyphNode *,GFxGlyphParam,std::ghash_node<GFxGlyphParam,GFxGlyphNode *,GFxGlyphParam>,std::ghashset_cached_entry<GFxGlyphParam,GFxGlyphParam> >::get

#ifndef GFC_NO_GLYPH_CACHE
// FUNCTION: 0x009E0190 GFxGlyphRasterCache::TextureEventHandler::OnChange

// FUNCTION: 0x009E01D0
GFxGlyphNode *GFxGlyphSlotQueue::FindGlyph(const GFxGlyphParam &gpArg)
{
    GFxGlyphNode **fVar = GlyphHTable.get(gpArg);
    return fVar ? *fVar : 0;
}

#endif
// FUNCTION: 0x009E0210 std::ghash<GFxGlyphParam,GFxGlyphNode *,GFxGlyphParam,std::ghash_node<GFxGlyphParam,GFxGlyphNode *,GFxGlyphParam>,std::ghashset_cached_entry<GFxGlyphParam,GFxGlyphParam> >::add

#ifndef GFC_NO_GLYPH_CACHE
// FUNCTION: 0x009E0270
GFxGlyphNode *GFxGlyphSlotQueue::AllocateGlyph(const GFxGlyphParam &gpArg, UInt wArg, UInt hArg)
{
    if (hArg > MaxSlotHeight || wArg == 0 || hArg == 0)
    {
        return 0;
    }

    if (hArg < MinSlotSpace)
        MinSlotSpace = hArg;
    if (wArg < MinSlotSpace)
        MinSlotSpace = wArg;

    GFxGlyphNode *glyphVar = findSpaceInSlots(wArg, hArg);
    if (glyphVar == 0)
    {
        glyphVar = allocateNewSlot(wArg, hArg);
        if (glyphVar == 0)
            glyphVar = extrudeOldSlot(wArg, hArg);
    }
    if (glyphVar)
    {
        glyphVar->Param = gpArg;
        glyphVar->Origin.x = 0;
        glyphVar->Origin.y = 0;
        SendGlyphToBack(glyphVar);
        if (!GlyphHTable.get(gpArg))
            GlyphHTable.add(gpArg, glyphVar);
    }
    return glyphVar;
}

// Rasterizes or copies one glyph and queues its rectangle for a texture update.
// FUNCTION: 0x009E0340
GFxGlyphNode *GFxGlyphRasterCache::rasterizeAndPack(GRenderer *renderer, const GFxGlyphParam &gp, bool useRaster,
                                                    const GFxShapeBase *shape, UInt size, GFxLog *log)
{
    const GFxGlyphRaster *bitmap = 0;
    if (useRaster)
        bitmap = gp.pFont->GetGlyphRaster(gp.GlyphIndex, gp.FontSize);
    if (!shape && !bitmap)
    {
        return 0;
    }

    UInt i;
    UInt j;
    UInt stretch = gp.GetStretch();
    UInt blurX = (UInt)(gp.GetBlurX() + 0.5f);
    UInt blurY = (UInt)(gp.GetBlurY() + 0.5f);
    if (blurX == 0 && gp.BlurX)
        blurX = 1;
    if (blurY == 0 && gp.BlurY)
        blurY = 1;
    Rasterizer.Reset();
    if (!bitmap)
    {
        if (shape->HintedGlyphSize == 0)
        {
            int lower = 0, upper = 0;
            bool fit = false;
            if (gp.IsOptRead() && gp.IsAutoFit() && size > 96 && (gp.pFont->HasLayout() || gp.pFont->IsDeviceFont()))
            {
                lower = gp.pFont->GetLowerCaseTop(log);
                upper = gp.pFont->GetUpperCaseTop(log);
                if (lower && upper)
                    fit = true;
            }
            shape->MakeCompoundShape(&Shape, (GFxFontPackParams::GlyphBoundBox / MaxSlotHeight) * 0.5f);
            if (fit)
            {
                Fitter.Reset();
                int nominal = size * 4;
                if (nominal > 2048)
                    nominal = 2048;
                Fitter.SetNominalFontHeight(nominal);
                Float scale = Fitter.GetNominalFontHeight() / 1024.0f;
                for (i = 0; i < Shape.GetNumPaths(); ++i)
                {
                    const GCompoundShape::SPath &path = Shape.GetPath(i);
                    if (path.GetNumVertices() <= 2)
                        continue;
                    Fitter.MoveTo((SInt16)(path.GetVertex(0).x * scale), -(SInt16)(path.GetVertex(0).y * scale));
                    for (j = 1; j < path.GetNumVertices(); ++j)
                        Fitter.LineTo((SInt16)(path.GetVertex(j).x * scale), -(SInt16)(path.GetVertex(j).y * scale));
                }
                Fitter.FitGlyph(size >> 4, 0, int(lower * scale), int(upper * scale));
                scale = Float(1.0 / Fitter.GetUnitsPerPixelY());
                for (i = 0; i < Fitter.GetNumContours(); ++i)
                {
                    const GFxGlyphFitter::ContourType &contour = Fitter.GetContour(i);
                    if (contour.NumVertices <= 2)
                        continue;
                    GFxGlyphFitter::VertexType point = Fitter.GetVertex(contour, 0);
                    Fitter.SnapVertex(point);
                    Rasterizer.MoveTo(point.x * scale * stretch, -point.y * scale);
                    for (j = 1; j < contour.NumVertices; ++j)
                    {
                        point = Fitter.GetVertex(contour, j);
                        Fitter.SnapVertex(point);
                        Rasterizer.LineTo(point.x * scale * stretch, -point.y * scale);
                    }
                    Rasterizer.ClosePolygon();
                }
            }
            else
                Rasterizer.AddShapeScaled(Shape, (stretch * size) / 16384.0f, size / 16384.0f, 0.0f, 0.0f);
        }
        else
        {
            shape->MakeCompoundShape(&Shape, 10.0f);
            Float scale = Float(size) / (UInt(shape->HintedGlyphSize) * SubpixelSizeScale * 20);
            Rasterizer.AddShapeScaled(Shape, stretch * scale, scale, 0.0f, 0.0f);
        }
    }

    int padX = SlotPadding + blurX, padY = SlotPadding + blurY;
    int left = -padX, right = padX, top = -padY, bottom = padY;
    bool rendered = false;
    if (bitmap)
    {
        left = -(bitmap->OriginX + padX);
        top = -(bitmap->OriginY + padY);
        right = bitmap->Width - bitmap->OriginX - 1 + padX;
        bottom = bitmap->Height - bitmap->OriginY - 1 + padY;
    }
    else if (Rasterizer.SortCells())
    {
        left = Rasterizer.GetMinX() - padX;
        right = Rasterizer.GetMaxX() + padX;
        top = Rasterizer.GetMinY() - padY;
        bottom = Rasterizer.GetMaxY() + padY;
        rendered = true;
    }
    UInt width = right - left + 1;
    UInt height = bottom - top + 1;
    GImage &image = *TexUpdBuffer;
    if (height > MaxSlotHeight)
        height = MaxSlotHeight;
    if (width > image.Width)
        width = image.Width;
    GFxGlyphNode *glyph = SlotQueue.AllocateGlyph(gp, width, height);
    if (!glyph)
        return 0;
    if (!initTextureIfRequired(renderer, GetTextureId(glyph)))
        return 0;
    UInt x, y;
    if (!TexUpdPacker.Allocate(width, height, &x, &y))
    {
        UpdateTextures(renderer);
        if (!TexUpdPacker.Allocate(width, height, &x, &y))
            return 0;
    }
    glyph->Origin.x = SInt16(glyph->Rect.x - left);
    glyph->Origin.y = SInt16(glyph->Rect.y - top);
    for (i = 0; i < height; ++i)
        memset(image.pData + ((y + i) * image.Pitch + x), 0, width);
    if (bitmap)
    {
        for (i = 0; i < bitmap->Height; ++i)
            memcpy(image.pData + ((y + padY + i) * image.Pitch + x + padX), &bitmap->Raster[i * bitmap->Width],
                   bitmap->Width);
    }
    else if (rendered)
    {
        Float gamma = 1.0f;
        if (gp.BlurX || gp.BlurY)
            gamma = 0.4f;
        if (gamma != Rasterizer.GetGamma())
            Rasterizer.SetGamma(gamma);
        if (width < 5 || stretch < 3)
        {
            for (i = 0; i < Rasterizer.GetNumScanlines(); ++i)
                Rasterizer.SweepScanline(i, image.GetScanline(y + padY + i) + x + padX, 1);
        }
        else
        {
            for (i = 0; i < Rasterizer.GetNumScanlines(); ++i)
            {
                memset(image.GetScanline(y) + x, 0, width);
                Rasterizer.SweepScanline(i, image.GetScanline(y) + x + padX, 1);
                filterScanline(image.GetScanline(y) + x, image.GetScanline(y + padY + i) + x, width);
            }
            memset(image.GetScanline(y) + x, 0, width);
        }
        if (gp.BlurX || gp.BlurY)
        {
            if (gp.IsKnockOut())
                makeKnockOutCopy(image, x, y, width, height);
            int bias;
            if (gp.IsFineBlur())
            {
                recursiveBlur(image, x, y, width, height, gp.GetBlurX(), gp.GetBlurY());
                bias = 8;
            }
            else
            {
                stackBlur(image, x, y, width, height, blurX, blurY);
                bias = 2;
            }
            if (gp.BlurStrength != 16)
            {
                Float strength = gp.GetBlurStrength();
                strengthenImage(image, x, y, width, height, strength, strength <= 1.0f ? 0 : bias);
            }
            if (gp.IsKnockOut())
                knockOut(image, x, y, width, height);
        }
    }
    GlyphUpdateType update;
    update.TextureId = GetTextureId(glyph);
    update.Rect.src.SetRect(x, y, x + width, y + height);
    update.Rect.dest.SetPoint(glyph->Rect.x, glyph->Rect.y);
    GlyphsToUpdate.add(update);
    ++Textures[update.TextureId].NumGlyphsToUpdate;
    return glyph;
}

// FUNCTION: 0x009E0FB0
GFxGlyphNode *GFxGlyphRasterCache::GetGlyph(GRenderer *renArg, const GFxGlyphParam &gpArg, bool canUseRasterArg,
                                            const GFxShapeCharacterDef *shapeArg, UInt subpixelSizeArg, GFxLog *logArg)
{
    GFxGlyphNode *glyphVar = SlotQueue.FindGlyph(gpArg);
    if (glyphVar)
    {

        SlotQueue.SendGlyphToBack(glyphVar);
        return glyphVar;
    }
    glyphVar = rasterizeAndPack(renArg, gpArg, canUseRasterArg, reinterpret_cast<const GFxShapeBase *>(shapeArg),
                                subpixelSizeArg, logArg);
    return glyphVar;
}

#endif
