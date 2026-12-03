// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxFontGlyphPacker.h"
#include "gfx/GImage.h"
#include <math.h>

// FUNCTION: 0x009793E0
void GFxFontGlyphPacker::rasterizeGlyph(GImage *texImage, GlyphInfo *gi)
{
    GFxShapeBase *pshape = gi->pFont->GetGlyphShape(gi->GlyphIndex, 0);
    if (pshape)
    {
        Float scale = (Float)((1536.0 / PackTextureConfig.NominalSize) * 0.5);
        pshape->MakeCompoundShape(&CompoundShape, scale);
        Rasterizer.Reset();
        Float factor = (Float)(PackTextureConfig.NominalSize / 1536.0);
        Rasterizer.AddShape(CompoundShape, factor);
        if (Rasterizer.SortCells())
        {
            UInt numScanlines = Rasterizer.GetMaxY() - Rasterizer.GetMinY() + 1;
            int offset = PackTextureConfig.PadPixels;
            int x = (int)(float)floor((double)gi->PixBounds.Left) + offset;
            int y = (int)(float)floor((double)gi->PixBounds.Top) + offset;
            for (UInt i = 0; i < numScanlines; ++i)
            {
                Rasterizer.SweepScanline(i, texImage->pData + (i + y) * texImage->Pitch + x);
            }
        }
        pshape->Release();
    }
}

// FUNCTION: 0x00979510
Float GSTDCALL GFxFontPackParams::GetTextureGlyphMaxHeight(const GFxFontResource *f)
{
    GFxFontPackParams::TextureConfig conf;
    f->GetTextureConfig(&conf);
    return (Float)(conf.NominalSize * 0.6666666666666666);
}
