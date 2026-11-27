// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GRenderer.h"
#include "gfx/GFxStyles.h"
#include "gfx/GFxScale9Grid.h"
#include "gfx/GFxDisplayContext.h"

// FUNCTION: 0x009D4E40 GFxTexture9Grid::Display
void GFxTexture9Grid::Display(GFxDisplayContext &context,
                              const GFxFillStyle &style,
                              const GRenderer::Matrix &mat) {
  if (NumBitmaps) {
    GRenderer::FillTexture texture;
    style.GetFillTexture(&texture, context, ScaleMultiplierInv, 0);
    context.GetRenderer()->DrawBitmaps(Bitmaps, NumBitmaps, 0, NumBitmaps,
                                       texture.pTexture, mat);
  }
}
