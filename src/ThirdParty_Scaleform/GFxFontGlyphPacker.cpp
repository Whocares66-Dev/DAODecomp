// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxFontGlyphPacker.h"
#include "gfx/GImage.h"
#include <math.h>
#include <string.h>

// Generates packed alpha font texture images and populates texture glyphs.

// FUNCTION: 0x00979600 GFxFontGlyphPacker::GlyphInfo::GlyphInfo

// FUNCTION: 0x00979930
void GFxFontGlyphPacker::generateTextures(GTL::garray<GlyphInfo>* glyphs, UInt numTextures)
{
    UInt i, j;
    for (i = 0; i < numTextures; ++i)
    {
        int width = 0;
        int height = 0;
        for (j = 0; j < glyphs->size(); ++j)
        {
            const GlyphInfo& gi = (*glyphs)[j];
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
                GlyphInfo& gi = (*glyphs)[j];
                if (gi.TextureIdx == i)
                    rasterizeGlyph(pimage, &gi);
            }

            xscale = 1.0f / Float(pimage->Width);
            yscale = 1.0f / Float(pimage->Height);

            textureId = pTextureIdGen->GenerateNextId();

            GFxImageCreateInfo info(pimage, GFxResource::Use_FontTexture, pRenderConfig, pLog);
            info.ThreadedLoading = ThreadedLoading;
            pimageInfo = *(GImageInfoBase*)pImageCreator->CreateImage(reinterpret_cast<GUI::ImageCreateInfo&>(info));
            pimageRes = *new GFxImageResource(pimageInfo, GFxResource::Use_FontTexture);
        }

        for (j = 0; j < glyphs->size(); ++j)
        {
            GlyphInfo gi = (*glyphs)[j];
            if (gi.GlyphReuse != ~0u)
            {
                const GlyphInfo& gi2 = (*glyphs)[gi.GlyphReuse];
                gi.TextureIdx = gi2.TextureIdx;
                gi.PixBounds = gi2.PixBounds;
                gi.PixOrigin = gi2.PixOrigin;
            }
            if (gi.TextureIdx == i)
            {
                GPtr<GFxTextureGlyph> tg = *new GFxTextureGlyph;
                tg->SetImageResource(pimageRes);
                tg->UvBounds.Left   = gi.PixBounds.Left   * xscale;
                tg->UvBounds.Top    = gi.PixBounds.Top    * yscale;
                tg->UvBounds.Right  = gi.PixBounds.Right  * xscale;
                tg->UvBounds.Bottom = gi.PixBounds.Bottom * yscale;
                tg->UvOrigin.x      = gi.PixOrigin.x      * xscale;
                tg->UvOrigin.y      = gi.PixOrigin.y      * yscale;

                GFxTextureGlyphData* ptgd = gi.pFont->GetTextureGlyphData();
                tg->SetImageResource(pimageRes);
                ptgd->AddTextureGlyph(gi.GlyphIndex, *tg);
                ptgd->AddTexture(textureId, pimageRes);
            }
        }
    }
}

// FUNCTION: 0x00979F50 std::ghash_set::add
template void GFxFontGlyphPacker::GlyphGeometryHashType::container::add<
    GTL::ghash_node<GFxFontGlyphPacker::GlyphGeometryKey, UInt, GFxFontGlyphPacker::GlyphGeometryKey> >(
    const GTL::ghash_node<GFxFontGlyphPacker::GlyphGeometryKey, UInt, GFxFontGlyphPacker::GlyphGeometryKey>&,
    size_t);

// FUNCTION: 0x0097A6E0 std::ghash_set::add<node_ref>
template void GFxFontGlyphPacker::GlyphGeometryHashType::container::add<
    GTL::ghash_node<GFxFontGlyphPacker::GlyphGeometryKey, UInt, GFxFontGlyphPacker::GlyphGeometryKey>::node_ref>(
    const GTL::ghash_node<GFxFontGlyphPacker::GlyphGeometryKey, UInt, GFxFontGlyphPacker::GlyphGeometryKey>::node_ref&,
    size_t);
