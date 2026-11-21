#include <d3d9.h>

namespace D3DDriver {

class D3DGraphicsDriver;

class D3DTextureCubeMap {
public:
    int pad0[0x54 / 4];
    D3DTextureCubeMap(IDirect3DCubeTexture9* tex, unsigned edge, unsigned levels, unsigned usage, unsigned format, int bpp, int pool, D3DGraphicsDriver* driver);
};

struct TextureFlags {
    unsigned dynamic : 1;
    unsigned writeOnly : 1;
    unsigned autoGenMipmap : 1;
    unsigned renderTarget : 1;
};

class D3DGraphicsDriver {
public:
    int pad0[0x100 / 4];
    IDirect3DDevice9* device;  // +0x100
    static unsigned s_poolToD3D[4];
    static unsigned s_formatToD3D[42];
    static unsigned s_formatElementSize[42];
    D3DTextureCubeMap* CreateTextureCubeMap(unsigned edge, unsigned levels, unsigned flags, unsigned fmt, unsigned pool);
};

}

class Stub {
public:
    void SetDword_0x10(unsigned v);
};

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
D3DDriver::D3DTextureCubeMap* D3DDriver::D3DGraphicsDriver::CreateTextureCubeMap(unsigned edge, unsigned levels, unsigned flags, unsigned fmt, unsigned pool)
{
    unsigned f = flags;
    unsigned p;
    unsigned usage = ConvertUsage(f, pool, p);
    unsigned format = s_formatToD3D[fmt];
    if (f & 8) p = 0;
    IDirect3DCubeTexture9* tex;
    device->CreateCubeTexture(edge, levels, usage, (D3DFORMAT)format, (D3DPOOL)p, &tex, 0);
    unsigned bpp = s_formatElementSize[fmt];
    D3DTextureCubeMap* result = new D3DTextureCubeMap(tex, edge, levels, usage, format, bpp, pool, this);
    ((Stub*)result)->SetDword_0x10(fmt);
    return result;
}
