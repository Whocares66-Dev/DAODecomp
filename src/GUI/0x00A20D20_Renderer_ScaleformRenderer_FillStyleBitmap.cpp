#include "Renderer/ScaleformRenderer.h"

// FUNCTION: 0x00A20D20
void Renderer::ScaleformRenderer::FillStyleBitmap(const FillTexture* fill)
{
    fillStyles[0].SetBitmap(fill, &cxform);
}
