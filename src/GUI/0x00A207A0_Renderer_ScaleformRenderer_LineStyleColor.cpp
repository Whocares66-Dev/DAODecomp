#include "Renderer/ScaleformRenderer.h"

// FUNCTION: 0x00A207A0
void Renderer::ScaleformRenderer::LineStyleColor(GColor color)
{
    fillStyles[1].SetColor(cxform.Transform(color));
}
