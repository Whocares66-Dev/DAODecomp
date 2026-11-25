#include "D3DDriver/D3DGraphicsDriver.h"
#include "D3DDriver/D3DUmbraRenderer.h"

// FUNCTION: 0x00869D40
void D3DDriver::D3DGraphicsDriver::DestroyUmbraRenderer(void* renderer)
{
    delete umbraRenderer;
    umbraRenderer = 0;
}
