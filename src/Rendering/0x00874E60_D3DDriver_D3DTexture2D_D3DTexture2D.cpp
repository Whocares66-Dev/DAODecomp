#include "D3DDriver/D3DTexture2D.h"

namespace D3DDriver { inline D3DTextureMixIn::~D3DTextureMixIn() {} }

// FUNCTION: 0x00874E60
D3DDriver::D3DTexture2D::~D3DTexture2D()
{
    if (deviceTexture != 0) {
        deviceTexture->Release();
        deviceTexture = 0;
    }
}
