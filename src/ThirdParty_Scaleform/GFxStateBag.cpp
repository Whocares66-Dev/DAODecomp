#include "GFxStateBag.h"
#include "gfx/GFxRenderConfig.h"

// FUNCTION: 0x00510EE0
GFxRenderConfig **GFxStateBag::GetRenderConfig(GFxRenderConfig **out)
{
    volatile int unused = 0;
    *out = static_cast<GFxRenderConfig *>(GetState(GFxState::State_RenderConfig));
    return out;
}
