// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "GFxRenderConfig.h"
extern float DAT_00AE7540;
// FUNCTION: 0x0090E5F0
GFxRenderConfig::GFxRenderConfig() : GFxState(GFxState::State_RenderConfig), MaxCurvePixelError(1.0f)
{
    RenderFlags = 0;
    StrokerAAWidth = 1.2f;
    RendererCapBits = 0;
    RendererVtxFmts = 0;
}
// FUNCTION: 0x0090E640
GFxRenderConfig::GFxRenderConfig(UInt a, UInt b, UInt c)
    : GFxState(GFxState::State_RenderConfig), MaxCurvePixelError(1.0f)
{
    StrokerAAWidth = DAT_00AE7540;
    RenderFlags = a;
    RendererCapBits = b;
    RendererVtxFmts = c;
}
// FUNCTION: 0x0090E6A0
void GFxRenderConfig::SetRenderer(GRenderer *r)
{
    pRenderer = r;
    if (r)
    {
        GRenderer::RenderCaps caps;
        r->GetRenderCaps(&caps);
        RendererCapBits = caps.CapBits;
        RendererVtxFmts = caps.VertexFormats;
    }
    else
    {
        RendererCapBits = 0;
        RendererVtxFmts = 0;
    }
}

float DAT_00AE7540 = 1.2f;
