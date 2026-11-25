#include "D3DDriver/D3DGraphicsDriver.h"
#include <d3d9.h>
#include "D3DDriver/D3DTexture2D.h"

namespace D3DDriver {

}

__forceinline unsigned ConvertUsage(unsigned f)
{
    unsigned a = f & 1;
    a = a << 1;
    a = a | (f & 4);
    a = a << 6;
    a = a | (f & 2);
    a = a << 1;
    a = a << 1;
    return a | ((f >> 3) & 1);
}

// FUNCTION: 0x00868FB0
Graphics::Texture2D* D3DDriver::D3DGraphicsDriver::CreateTexture2D(int width, int height, int levels, unsigned int usage, int formatIndex, int pool)
{
    unsigned inputUsage = usage;
    unsigned flags = ConvertUsage(inputUsage);
    flags &= 0xfffffdff;
    int d3dPool = s_poolToD3D[pool];
    inputUsage &= 8;
    if (inputUsage) { d3dPool = 0; pool = 0; }
    if (d3dPool == 0 && inputUsage == 0) flags |= 0x200;
    int d3dFormat = s_formatToD3D[formatIndex];
    device->CreateTexture(width, height, levels, flags, (D3DFORMAT)d3dFormat, (D3DPOOL)d3dPool, (IDirect3DTexture9**)&usage, 0);
    if (usage == 0) {
        return 0;
    }
    unsigned elementSize = s_formatElementSize[formatIndex];
    D3DTexture2D* result = new D3DTexture2D((IDirect3DTexture9*)usage, width, height, levels, flags, d3dFormat, elementSize, pool, this);
    result->SetFormat(formatIndex);
    return result;
}

