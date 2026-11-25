#include "D3DDriver/D3DRenderTarget.h"

// FUNCTION: 0x00876E90
void D3DDriver::D3DRenderTarget::GetMemoryFootprint(int* a, int* b)
{
    *a = 0x58;
    if (depthSurfaceNotOwned) {
        *b = 0;
        return;
    }
    *b = vf04() * vf08() * 4;
}
