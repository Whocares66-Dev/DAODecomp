#include "Renderer/ScaleformRenderer.h"

// FUNCTION: 0x00A20D40
void Renderer::ScaleformRenderer::FillStyleGouraud(GouraudFillType type, const FillTexture* tex0, const FillTexture* tex1, const FillTexture* tex2)
{
    fillStyles[0].SetGouraud(type, tex0, tex1, tex2, &cxform);
}
