#include "D3DDriver/D3DTexture2D.h"

// FUNCTION: 0x00874B10
void D3DDriver::D3DTexture2D::OnDeviceLost(int unused)
{
    if (deviceTexture != 0) {
        deviceTexture->Release();
    }
    deviceTexture = 0;
}
