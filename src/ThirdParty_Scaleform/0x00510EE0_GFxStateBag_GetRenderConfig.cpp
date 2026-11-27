#include "GFxStateBag.h"
class GFxRenderConfig;
// FUNCTION: 0x00510EE0
GFxRenderConfig** GFxStateBag::GetRenderConfig(GFxRenderConfig** out)
{
    volatile int unused = 0;
    *out = (GFxRenderConfig *)(GetState(1));
    return out;
}
