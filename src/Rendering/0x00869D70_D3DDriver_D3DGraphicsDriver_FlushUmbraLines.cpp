// The renderer header carries a partial driver declaration for its state-cache
// calls. Keep that view separate from the driver layout used by this function.
#define D3DGraphicsDriver D3DGraphicsDriver_UmbraStateCacheView
#include "D3DDriver/D3DUmbraRenderer.h"
#undef D3DGraphicsDriver

namespace D3DDriver {
class D3DGraphicsDriver {
public:
    int pad0[0x736c / 4];
    D3DUmbraRenderer* umbraRenderer;
    void FlushUmbraLines();
};
}

// FUNCTION: 0x00869D70
void D3DDriver::D3DGraphicsDriver::FlushUmbraLines()
{
    if (umbraRenderer != 0)
        umbraRenderer->FlushLines();
}
