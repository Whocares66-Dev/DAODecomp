// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxLoadProcess.h"
#include "gfx/GFxImageResource.h"
#include "gfx/GFxTagLoaders.h"
#include "gfx/GFxFontResource.h"

GFxResourceHandle GFx_CreateImageFileResource(
    GFxLoadProcess* p, GFxResourceId rid,
    const char* pimageFileName, const char* pimageExportName,
    UInt16 bitmapFormat, UInt16 targetWidth, UInt16 targetHeight);

// FUNCTION: 0x00912770
void GSTDCALL GFx_FontTextureInfoLoader(GFxLoadProcess* p, const GFxTagInfo& tagInfo)
{
    GFxStream* in = p->GetStream();
    GFxResourceId textureId(in->ReadU32());
    UInt16 bitmapFormat = in->ReadU16();
    char* pimageFileName = in->ReadStringWithLength();

    GFxFontPackParams::TextureConfig tconfig;
    tconfig.TextureWidth  = in->ReadU16();
    tconfig.TextureHeight = in->ReadU16();
    tconfig.PadPixels     = in->ReadU8();
    tconfig.NominalSize   = in->ReadU16();

    in->LogParse("  FontTextureInfo: tagInfo.TagType = %d, id = 0x%X, fmt = %d, name = '%s', w = %d, h = %d\n",
        tagInfo.TagType, textureId.GetIdValue(), bitmapFormat, pimageFileName,
        tconfig.TextureWidth, tconfig.TextureHeight);

    GFxResourceHandle rh = GFx_CreateImageFileResource(p, textureId, pimageFileName, "",
        bitmapFormat, (UInt16)tconfig.TextureWidth, (UInt16)tconfig.TextureHeight);

    GTL::garray<GPtr<GFxTextureGlyph> > texGlyphs;
    UInt numTexGlyphs = in->ReadU16();
    in->LogParse("  PadPixels = %d, nominal glyph size = %d, numTexGlyphs = %d\n",
        tconfig.PadPixels, tconfig.NominalSize, numTexGlyphs);

    for (UInt i = 0; i < numTexGlyphs; i++)
    {
        GRectF uvBounds;
        uvBounds.Left   = in->ReadFloat();
        uvBounds.Top    = in->ReadFloat();
        uvBounds.Right  = in->ReadFloat();
        uvBounds.Bottom = in->ReadFloat();

        GPointF uvOrigin;
        uvOrigin.x = in->ReadFloat();
        uvOrigin.y = in->ReadFloat();

        in->LogParse("  TEXGLYPH[%d]: uvBnd.Left = %f, uvBnd.Top = %f, uvBnd.Right = %f, uvBnd.Bottom = %f\n",
            i, uvBounds.Left, uvBounds.Top, uvBounds.Right, uvBounds.Bottom);
        in->LogParse("                uvOrigin.x = %f, uvOrigin.y = %f\n",
            uvOrigin.x, uvOrigin.y);

        GPtr<GFxTextureGlyph> pglyph = *new GFxTextureGlyph();
        pglyph->SetImageResource(rh);
        pglyph->UvBounds = uvBounds;
        pglyph->UvOrigin = uvOrigin;
        texGlyphs.push_back(pglyph);
    }

    UInt numFonts = in->ReadU16();
    in->LogParse("  NumFonts = %d\n", numFonts);

    for (UInt i = 0; i < numFonts; i++)
    {
        UInt fontId = in->ReadU16();
        GFxFontData* pfontData = p->GetFontData(GFxResourceId(fontId));
        if (pfontData)
        {
            GPtr<GFxTextureGlyphData> pdata = pfontData->GetTextureGlyphData();
            if (!pdata)
            {
                pdata = *new GFxTextureGlyphData(pfontData->GetGlyphShapeCount(), true);
                if (pdata)
                {
                    pdata->SetTextureConfig(tconfig);
                    pfontData->SetTextureGlyphData(pdata);
                }
            }
            if (pdata)
                pdata->AddTexture(textureId, rh);

            UInt numGlyphs = in->ReadU16();
            for (UInt j = 0; j < numGlyphs; j++)
            {
                UInt glyphIdx    = in->ReadU16();
                UInt texGlyphIdx = in->ReadU16();
                if (pdata)
                    pdata->AddTextureGlyph(glyphIdx, *texGlyphs[texGlyphIdx]);
            }
        }
    }

    in->LogParse("\n");
    if (pimageFileName)
        GFREE(pimageFileName);
}
