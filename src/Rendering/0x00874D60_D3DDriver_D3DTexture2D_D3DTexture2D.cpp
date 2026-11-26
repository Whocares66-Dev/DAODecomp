#include "D3DDriver/D3DTexture2D.h"

// FUNCTION: 0x00874D60
D3DDriver::D3DTexture2D::D3DTexture2D(IDirect3DTexture9* texture, int width, int height,
                                      int levels, unsigned usage, int format,
                                      unsigned bytesPerPixel, int pool, D3DGraphicsDriver* driver)
    : D3DTextureMixIn(driver), D3DResetable(driver)
{
    this->width = width;
    this->height = height;
    deviceTexture = texture;
    this->usage = usage;
    this->format = format;
    this->bytesPerPixel = bytesPerPixel;
    this->pool = pool;
    unk60 = 0;
    unk64 = false;
    this->levels = levels;
    RegisterTextureMemory();
}
