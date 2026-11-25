#include "D3DDriver/D3DGraphicsDriver.h"
#include "D3DDriver/D3DUmbraRenderer.h"

// FUNCTION: 0x00869CC0
void* D3DDriver::D3DGraphicsDriver::GetUmbraRenderer()
{
    if (umbraRenderer == 0) {
        umbraRenderer = new D3DUmbraRenderer(device, this);
    }
    return umbraRenderer;
}
