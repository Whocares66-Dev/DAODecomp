#include "D3DDriver/D3DGraphicsDriver.h"

namespace D3DDriver { class D3DGraphicsDriver; }
#include "D3DDriver/D3DTextureCubeMap.h"

namespace D3DDriver {

struct TextureFlags {
    unsigned dynamic : 1;
    unsigned writeOnly : 1;
    unsigned autoGenMipmap : 1;
    unsigned renderTarget : 1;
};

}

static __forceinline int ConvertUsage(unsigned f, unsigned pool, unsigned& p)
{
    int a = f & 1;
    a = a << 1;
    a = a | (f & 4);
    a = a << 6;
    a = a | (f & 2);
    a = a << 1;
    a = a << 1;
    p = D3DDriver::D3DGraphicsDriver::s_poolToD3D[pool];
    return a | ((f >> 3) & 1);
}

// FUNCTION: 0x008693C0
Graphics::TextureCubeMap* D3DDriver::D3DGraphicsDriver::CreateTextureCubeMap(unsigned int edge, unsigned int levels, unsigned int flags, unsigned int fmt, unsigned int pool)
{
    unsigned f = flags;
    unsigned p;
    unsigned usage = ConvertUsage(f, pool, p);
    unsigned format = s_formatToD3D[fmt];
    if (f & 8) p = 0;
    IDirect3DCubeTexture9* tex;
    device->CreateCubeTexture(edge, levels, usage, (D3DFORMAT)format, (D3DPOOL)p, reinterpret_cast<IDirect3DCubeTexture9**>(&tex), 0);
    unsigned bpp = s_formatElementSize[fmt];
    D3DTextureCubeMap* result = new D3DTextureCubeMap(tex, edge, levels, usage, format, bpp, pool, this);
    result->SetFormat(fmt);
    return result;
}
