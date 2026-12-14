// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "GFxRenderConfig.h"

static const float g_gfxDefaultStrokerAAWidth = 1.2f;

// FUNCTION: 0x0090E5F0
GFxRenderConfig::GFxRenderConfig() : GFxState(GFxState::State_RenderConfig), MaxCurvePixelError(1.0f)
{
    RenderFlags = 0;
    StrokerAAWidth = g_gfxDefaultStrokerAAWidth;
    RendererCapBits = 0;
    RendererVtxFmts = 0;
}

// FUNCTION: 0x0090E640
GFxRenderConfig::GFxRenderConfig(UInt rendererFlags, UInt rendererCapBits, UInt rendererVtxFmts)
    : GFxState(GFxState::State_RenderConfig), MaxCurvePixelError(1.0f)
{
    StrokerAAWidth = g_gfxDefaultStrokerAAWidth;
    RenderFlags = rendererFlags;
    RendererCapBits = rendererCapBits;
    RendererVtxFmts = rendererVtxFmts;
}

// FUNCTION: 0x0090E6A0
void GFxRenderConfig::SetRenderer(GRenderer *renderer)
{
    pRenderer = renderer;
    if (renderer)
    {
        GRenderer::RenderCaps caps;
        renderer->GetRenderCaps(&caps);
        RendererCapBits = caps.CapBits;
        RendererVtxFmts = caps.VertexFormats;
    }
    else
    {
        RendererCapBits = 0;
        RendererVtxFmts = 0;
    }
}
