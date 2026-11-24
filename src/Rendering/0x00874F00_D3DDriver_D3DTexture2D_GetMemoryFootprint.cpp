#include "D3DDriver/D3DTexture2D.h"

// FUNCTION: 0x00874F00
void D3DDriver::D3DTexture2D::GetMemoryFootprint(int* size, int* footprint)
{
    *footprint = 0;
    *size = 0x68;
    int a = GetWidth();
    int b = GetHeight();
    unsigned fmt = format;
    if (fmt == 0x31545844 || fmt == 0x32545844 || fmt == 0x33545844 ||
        fmt == 0x34545844 || fmt == 0x35545844 || fmt == 0x32495441) {
        a = a / 4;
        b = b / 4;
    }
    int total = bytesPerPixel * b * a;
    *footprint = total;
    if (levels == 0) {
        *footprint = (total * 4) / 3;
        return;
    }
    int div = 1;
    int n = levels - 1;
    while (n != 0) {
        div = div * 4;
        *footprint = *footprint + (bytesPerPixel * b * a) / div;
        --n;
    }
}
