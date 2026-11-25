#include "D3DDriver/D3DGraphicsDriver.h"
#include "D3DDriver/D3DUmbraRenderer.h"

// FUNCTION: 0x00869D70
void D3DDriver::D3DGraphicsDriver::FlushUmbraLines()
{
    if (umbraRenderer != 0)
        umbraRenderer->FlushLines();
}
