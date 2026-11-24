#include "D3DDriver/D3DTexture2D.h"

// FUNCTION: 0x00874B30
void D3DDriver::D3DTexture2D::ReleaseForReset(int unused)
{
    if (pool != 1) {
        OnDeviceLost(unused);
    }
}
