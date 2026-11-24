#include "D3DDriver/D3DTexture2D.h"

// FUNCTION: 0x00874E50
bool D3DDriver::D3DTexture2D::HasDeviceTexture()
{
    return deviceTexture ? true : false;
}
