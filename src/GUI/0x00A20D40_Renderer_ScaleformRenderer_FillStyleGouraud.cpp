#include "Renderer/ScaleformRenderer/FillStyle.h"

// FUNCTION: 0x00A20D40
void __fastcall FillStyleGouraud(Renderer::ScaleformRenderer* renderer, void*, int gfillType, void* tex0, void* tex1, void* tex2)
{
    Renderer::ScaleformRenderer::FillStyle* fillStyle = reinterpret_cast<Renderer::ScaleformRenderer::FillStyle*>(reinterpret_cast<char*>(renderer) + 0x30C);
    fillStyle->SetGouraud(gfillType, static_cast<const Mat*>(tex0), static_cast<const Mat*>(tex1), static_cast<const Mat*>(tex2), reinterpret_cast<char*>(renderer) + 0x20C);
}
