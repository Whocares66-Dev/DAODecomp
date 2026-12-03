// The original translation unit of the object 0x00000000..0xFFFFFFFF (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxFontGlyphPacker.h"
#include "gfx/GImage.h"
#include <math.h>
#include <string.h>

// Generates packed alpha font texture images and populates texture glyphs.

// FUNCTION: 0x00911BC0 GFxTextureGlyphData::GFxTextureGlyphData

// FUNCTION: 0x00979600 GFxFontGlyphPacker::GlyphInfo::GlyphInfo

// FUNCTION: 0x00979670 GPodBVector<GRectPacker::RectType,8>::allocateBlock
template void GPodBVector<GRectPacker::RectType, 8>::allocateBlock(unsigned);

// FUNCTION: 0x009796E0 std::garray<GFxFontGlyphPacker::GlyphInfo>::resize_impl
// FUNCTION: 0x00979750 std::ghash_set::set_raw_capacity
template void GFxFontGlyphPacker::GlyphGeometryHashType::container::set_raw_capacity(size_t);
// FUNCTION: 0x009798A0 std::ghash_set<std::ghash_node<GFxFontGlyphPacker::GlyphGeometryKey,unsigned int,GFxFontGlyphPacker::GlyphGeometryKey>,std::ghash_node<GFxFontGlyphPacker::GlyphGeometryKey,unsigned int,GFxFontGlyphPacker::GlyphGeometryKey>::node_hashf,std::ghash_node<GFxFontGlyphPacker::GlyphGeometryKey,unsigned int,GFxFontGlyphPacker::GlyphGeometryKey>::node_althashf,std::ghashset_entry<std::ghash_node<GFxFontGlyphPacker::GlyphGeometryKey,unsigned int,GFxFontGlyphPacker::GlyphGeometryKey>,std::ghash_node<GFxFontGlyphPacker::GlyphGeometryKey,unsigned int,GFxFontGlyphPacker::GlyphGeometryKey>::node_hashf> >::find_index_core<GFxFontGlyphPacker::GlyphGeometryKey>
// FUNCTION: 0x0097A6B0 std::garray_base<GFxFontGlyphPacker::GlyphInfo,std::garray<GFxFontGlyphPacker::GlyphInfo> >::push_back
// FUNCTION: 0x0097A850 std::ghash<GFxFontGlyphPacker::GlyphGeometryKey,unsigned int,GFxFontGlyphPacker::GlyphGeometryKey,std::ghash_node<GFxFontGlyphPacker::GlyphGeometryKey,unsigned int,GFxFontGlyphPacker::GlyphGeometryKey>,std::ghashset_cached_entry<GFxFontGlyphPacker::GlyphGeometryKey,GFxFontGlyphPacker::GlyphGeometryKey> >::get

// FUNCTION: 0x00979930
void GFxFontGlyphPacker::generateTextures(GTL::garray<GlyphInfo> *glyphs, UInt numTextures)
{
    UInt i, j;
    for (i = 0; i < numTextures; ++i)
    {
        int width = 0;
        int height = 0;
        for (j = 0; j < glyphs->size(); ++j)
        {
            const GlyphInfo &gi = (*glyphs)[j];
            if (gi.TextureIdx == i)
            {
                if (int(ceilf(gi.PixBounds.Right)) > width)
                    width = UInt(ceilf(gi.PixBounds.Right));
                if (int(ceilf(gi.PixBounds.Bottom)) > height)
                    height = UInt(ceilf(gi.PixBounds.Bottom));
            }
        }

        UInt texWidth = PackTextureConfig.TextureWidth;
        UInt texHeight = PackTextureConfig.TextureHeight;
        if (UInt(width) <= texWidth / 2)
        {
            texWidth = 1;
            while (texWidth < UInt(width))
                texWidth <<= 1;
        }
        if (UInt(height) <= texHeight / 2)
        {
            texHeight = 1;
            while (texHeight < UInt(height))
                texHeight <<= 1;
        }

        GPtr<GImageInfoBase> pimageInfo;
        GPtr<GFxImageResource> pimageRes;
        GFxResourceId textureId;
        Float xscale, yscale;
        {
            GPtr<GImage> pimage = *new GImage(GImage::Image_A_8, texWidth, texHeight);
            memset(pimage->pData, 0, texWidth * texHeight);
            for (j = 0; j < glyphs->size(); ++j)
            {
                GlyphInfo &gi = (*glyphs)[j];
                if (gi.TextureIdx == i)
                    rasterizeGlyph(pimage, &gi);
            }

            xscale = 1.0f / Float(pimage->Width);
            yscale = 1.0f / Float(pimage->Height);

            textureId = pTextureIdGen->GenerateNextId();

            GFxImageCreateInfo info(pimage, GFxResource::Use_FontTexture, pRenderConfig, pLog);
            info.ThreadedLoading = ThreadedLoading;
            pimageInfo = *(GImageInfoBase *)pImageCreator->CreateImage(reinterpret_cast<GUI::ImageCreateInfo &>(info));
            pimageRes = *new GFxImageResource(pimageInfo, GFxResource::Use_FontTexture);
        }

        for (j = 0; j < glyphs->size(); ++j)
        {
            GlyphInfo gi = (*glyphs)[j];
            if (gi.GlyphReuse != ~0u)
            {
                const GlyphInfo &gi2 = (*glyphs)[gi.GlyphReuse];
                gi.TextureIdx = gi2.TextureIdx;
                gi.PixBounds = gi2.PixBounds;
                gi.PixOrigin = gi2.PixOrigin;
            }
            if (gi.TextureIdx == i)
            {
                GPtr<GFxTextureGlyph> tg = *new GFxTextureGlyph;
                tg->SetImageResource(pimageRes);
                tg->UvBounds.Left = gi.PixBounds.Left * xscale;
                tg->UvBounds.Top = gi.PixBounds.Top * yscale;
                tg->UvBounds.Right = gi.PixBounds.Right * xscale;
                tg->UvBounds.Bottom = gi.PixBounds.Bottom * yscale;
                tg->UvOrigin.x = gi.PixOrigin.x * xscale;
                tg->UvOrigin.y = gi.PixOrigin.y * yscale;

                GFxTextureGlyphData *ptgd = gi.pFont->GetTextureGlyphData();
                tg->SetImageResource(pimageRes);
                ptgd->AddTextureGlyph(gi.GlyphIndex, *tg);
                ptgd->AddTexture(textureId, pimageRes);
            }
        }
    }
}

// FUNCTION: 0x00979F00 GPodBVector<GRectPacker::RectType,8>::add
template void GPodBVector<GRectPacker::RectType, 8>::add(const GRectPacker::RectType &);

// FUNCTION: 0x00979F50 std::ghash_set::add
template void GFxFontGlyphPacker::GlyphGeometryHashType::container::add<
    GTL::ghash_node<GFxFontGlyphPacker::GlyphGeometryKey, UInt, GFxFontGlyphPacker::GlyphGeometryKey> >(
    const GTL::ghash_node<GFxFontGlyphPacker::GlyphGeometryKey, UInt, GFxFontGlyphPacker::GlyphGeometryKey> &, size_t);

// Packs all glyphs, or with separate textures per font each run of one font's
// glyphs; returns the texture count.
// FUNCTION: 0x0097A630
UInt GFxFontGlyphPacker::packGlyphRects(GTL::garray<GlyphInfo> *volatile glyphs) // HACK(0x0097A630)
{
    UInt texIdx = 0;
    if (pFontPackParams->GetUseSeparateTextures())
    {
        GTL::garray<GlyphInfo> *list = glyphs;
        UInt start = 0;
        for (UInt i = 1; i < list->size(); ++i)
        {
            if ((*list)[i - 1].pFont != (*list)[i].pFont)
            {
                texIdx = packGlyphRects(list, start, i, texIdx);
                start = i;
            }
        }
        return packGlyphRects(list, start, UInt(list->size()), texIdx);
    }
    GTL::garray<GlyphInfo> *list = glyphs;
    return packGlyphRects(list, 0, UInt(list->size()), 0);
}

// FUNCTION: 0x0097A6E0 std::ghash_set::add<node_ref>
template void GFxFontGlyphPacker::GlyphGeometryHashType::container::add<
    GTL::ghash_node<GFxFontGlyphPacker::GlyphGeometryKey, UInt, GFxFontGlyphPacker::GlyphGeometryKey>::node_ref>(
    const GTL::ghash_node<GFxFontGlyphPacker::GlyphGeometryKey, UInt, GFxFontGlyphPacker::GlyphGeometryKey>::node_ref &,
    size_t);

// FUNCTION: 0x0097A8A0 std::ghash<GFxFontGlyphPacker::GlyphGeometryKey,unsigned int,GFxFontGlyphPacker::GlyphGeometryKey,std::ghash_node<GFxFontGlyphPacker::GlyphGeometryKey,unsigned int,GFxFontGlyphPacker::GlyphGeometryKey>,std::ghashset_cached_entry<GFxFontGlyphPacker::GlyphGeometryKey,GFxFontGlyphPacker::GlyphGeometryKey> >::add

// FUNCTION: 0x0097A8E0
void GFxFontGlyphPacker::CreateTextureGlyphData(GTL::garray<GlyphInfo> *glyphs, GFxFontResource *f)
{
    if (f->GetGlyphShapeCount())
    {
        GPtr<GFxTextureGlyphData> tgd = *new GFxTextureGlyphData(f->GetGlyphShapeCount(), false);
        tgd->SetTextureConfig(PackTextureConfig);
        f->SetTextureGlyphData(tgd);

        Float scale = Float(PackTextureConfig.NominalSize / 1536.0);
        UInt n = f->GetGlyphShapeCount();
        for (UInt i = 0; i < n; i++)
        {
            const GFxTextureGlyph &tg = tgd->GetTextureGlyph(i);
            if (tg.HasImageResource())
                continue;

            GFxShapeBase *shape = f->GetFont()->GetGlyphShape(i, 0);
            if (!shape)
                continue;

            GRectF bounds;
            shape->ComputeBound(&bounds);
            if (bounds.Width() > 0 && bounds.Height() > 0)
            {
                Float pad = (Float)PackTextureConfig.PadPixels;
                GlyphInfo gi;
                gi.PixBounds.Left = scale * bounds.Left - pad;
                gi.PixBounds.Top = scale * bounds.Top - pad;
                gi.PixBounds.Right = pad + scale * bounds.Right;
                gi.PixBounds.Bottom = scale * bounds.Bottom + pad;
                gi.PixOrigin.x = 0;
                gi.PixOrigin.y = 0;
                if (gi.PixBounds.Width() > 0 && gi.PixBounds.Height() > 0)
                {
                    gi.GlyphReuse = ~0U;
                    gi.TextureIdx = ~0U;
                    gi.pFont = f;
                    gi.GlyphIndex = i;
                    GlyphGeometryKey key(f, shape, shape->vf07());
                    const UInt *reuse = GlyphGeometryHash.get(key);
                    if (reuse)
                        gi.GlyphReuse = *reuse;
                    else
                        GlyphGeometryHash.add(key, (UInt)glyphs->size());
                    glyphs->push_back(gi);
                }
            }
            shape->Release();
        }
    }
}
