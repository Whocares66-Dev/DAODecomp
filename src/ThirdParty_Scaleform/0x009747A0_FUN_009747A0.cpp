// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxFontCacheManager.h"

// Clips a glyph BitmapDesc's screen coordinates and interpolates its texture coordinates against a visible rectangle.
// FUNCTION: 0x009747A0
static __declspec(noinline) bool GFx_ClipBitmapDesc(GFxBatchPackageData::BitmapDesc* bdArg, const GRectF& visibleRectArg)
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
            clippedTextureVar.Left = bdArg->TextureCoords.Left +
                (clippedVar.Left - bdArg->Coords.Left) *
                bdArg->TextureCoords.Width() /
                bdArg->Coords.Width();

        if (bdArg->Coords.Top != clippedVar.Top)
            clippedTextureVar.Top = bdArg->TextureCoords.Top +
                (clippedVar.Top - bdArg->Coords.Top) *
                bdArg->TextureCoords.Height() /
                bdArg->Coords.Height();

        if (bdArg->Coords.Right != clippedVar.Right)
            clippedTextureVar.Right = bdArg->TextureCoords.Right -
                (bdArg->Coords.Right - clippedVar.Right) *
                bdArg->TextureCoords.Width() /
                bdArg->Coords.Width();

        if (bdArg->Coords.Bottom != clippedVar.Bottom)
            clippedTextureVar.Bottom = bdArg->TextureCoords.Bottom -
                (bdArg->Coords.Bottom - clippedVar.Bottom) *
                bdArg->TextureCoords.Height() /
                bdArg->Coords.Height();

        bdArg->Coords = clippedVar;
        bdArg->TextureCoords = clippedTextureVar;
    }
    return true;
}

bool EmitCall(GFxBatchPackageData::BitmapDesc* bdArg, const GRectF& visibleRectArg)
{
    return GFx_ClipBitmapDesc(bdArg, visibleRectArg);
}
