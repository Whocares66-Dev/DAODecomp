// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#define GenerateFontBitmaps Generate
#include "gfx/GFxFontGlyphPacker.h"
#undef GenerateFontBitmaps
#include <math.h>

// From src/ThirdParty_Scaleform/0x0097A200_FUN_0097A200.cpp
// FUNCTION: 0x0097A200
GFxFontGlyphPacker::~GFxFontGlyphPacker()
{
}

#pragma inline_depth(0)
static __forceinline void AddPackerRect(GRectPacker &packer, unsigned w, unsigned h, unsigned id)
{
    packer.AddRect(w, h, id);
}
#pragma inline_depth()

// From src/ThirdParty_Scaleform/0x0097A2C0_FUN_0097A2C0.cpp
// FUNCTION: 0x0097A2C0
UInt GFxFontGlyphPacker::packGlyphRects(GTL::garray<GlyphInfo> *glyphs, UInt start, UInt end, UInt texIdx)
{
    Packer.RemoveAll();
    UInt i;
    for (i = start; i < end; ++i)
    {
        GlyphInfo &gi = (*glyphs)[i];
        if (gi.GlyphReuse == ~0U)
        {
            Float r = (Float)ceil(gi.PixBounds.Right);
            Float x = gi.PixBounds.Left;
            Float b = (Float)ceil(gi.PixBounds.Bottom);
            AddPackerRect(Packer, (UInt)(r - (Float)floor(x)), (UInt)(b - (Float)floor(gi.PixBounds.Top)), i);
        }
    }
    Packer.Pack();
    for (i = 0; i < Packer.GetNumPacks(); ++i)
    {
        const GRectPacker::PackType &pack = Packer.GetPack(i);
        for (UInt j = 0; j < pack.NumRects; ++j)
        {
            const GRectPacker::RectType &rect = Packer.GetRect(pack, j);
            GlyphInfo &gi = (*glyphs)[rect.Id];
            Float r = (Float)ceil(gi.PixBounds.Right), x = gi.PixBounds.Left;
            Float b = (Float)ceil(gi.PixBounds.Bottom), y = gi.PixBounds.Top;
            gi.PixOrigin.x = (Float)rect.x - gi.PixBounds.Left;
            gi.PixOrigin.y = (Float)rect.y - gi.PixBounds.Top;
            gi.PixBounds.Left = (Float)rect.x;
            gi.PixBounds.Top = (Float)rect.y;
            gi.PixBounds.Right = (Float)(rect.x + (UInt)(r - (Float)floor(x)));
            gi.PixBounds.Bottom = (Float)(rect.y + (UInt)(b - (Float)floor(y)));
            gi.TextureIdx = i + texIdx;
        }
    }
    return texIdx + Packer.GetNumPacks();
}

// From src/ThirdParty_Scaleform/0x0097ACF0_FUN_0097ACF0.cpp
// FUNCTION: 0x0097ACF0
void GFx_GenerateFontBitmaps(GFxFontPackParams *params, const GTL::garray<GFxFontResource *> &fonts,
                             GFxImageCreator *pimageCreator, GFxRenderConfig *prenderConfig, GFxLog *plog,
                             GFxResourceId *pidGenerator, bool threadedLoading)
{
    if (params && pimageCreator)
    {
        GFxFontGlyphPacker packer(params, pimageCreator, prenderConfig, plog, pidGenerator, threadedLoading);
        packer.Generate(fonts);
    }
}
