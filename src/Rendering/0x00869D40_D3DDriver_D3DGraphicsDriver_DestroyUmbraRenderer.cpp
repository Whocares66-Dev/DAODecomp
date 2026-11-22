// The renderer header's driver view only describes the render-state prefix.
// Keep it distinct from the owning driver layout used by this method.
#define D3DGraphicsDriver D3DUmbraGraphicsDriver
#include "D3DDriver/D3DUmbraRenderer.h"
#undef D3DGraphicsDriver

namespace D3DDriver {
class D3DGraphicsDriver {
public:
    int pad0[0x736C / 4];
    D3DUmbraRenderer* umbraRenderer;
    void DestroyUmbraRenderer(void* renderer);
};
}

// FUNCTION: 0x00869D40
void D3DDriver::D3DGraphicsDriver::DestroyUmbraRenderer(void* renderer)
{
    delete umbraRenderer;
    umbraRenderer = 0;
}
