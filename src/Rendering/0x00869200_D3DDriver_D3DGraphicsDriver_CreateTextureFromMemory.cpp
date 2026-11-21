#include <d3d9.h>
HRESULT __stdcall D3DXCreateTextureFromFileInMemoryEx(IDirect3DDevice9*, const void*, unsigned, unsigned, unsigned, unsigned, unsigned, D3DFORMAT, D3DPOOL, unsigned, unsigned, D3DCOLOR, void*, void*, IDirect3DTexture9**);
namespace D3DDriver {
class D3DGraphicsDriver;
class D3DTexture2D {
    char pad[0x68];
public:
    D3DTexture2D(IDirect3DTexture9*, unsigned, unsigned, int, int, D3DFORMAT, int, int, D3DGraphicsDriver*);
    void SetFormat(int);
};
class D3DGraphicsDriver {
public:
    char pad[0x100];
    IDirect3DDevice9* device;
    char pad104[0x7360-0x104];
    int textureLoadWidth, textureLoadHeight;
    D3DTexture2D* CreateTextureFromMemory(const void*, unsigned);
};
}
// FUNCTION: 0x00869200
D3DDriver::D3DTexture2D* D3DDriver::D3DGraphicsDriver::CreateTextureFromMemory(const void* data, unsigned size)
{
    int w = textureLoadWidth < 0 ? -2 : textureLoadWidth;
    int h = textureLoadHeight < 0 ? -2 : textureLoadHeight;

    textureLoadWidth = -1;
    textureLoadHeight = -1;
    IDirect3DTexture9* tex = 0;
    if (D3DXCreateTextureFromFileInMemoryEx(device, data, size, w, h, 1, 0, D3DFMT_UNKNOWN, D3DPOOL_MANAGED, -1, -1, 0, 0, 0, &tex) < 0) return 0;
    IDirect3DSurface9* surf;
    tex->GetSurfaceLevel(0, &surf);
    D3DSURFACE_DESC desc;
    surf->GetDesc(&desc);
    int value;
    switch (desc.Format) {
    case 32: value=7; break;
    case 33: value=8; break;
    case 21: value=3; break;
    case 22: value=4; break;
    case 20: value=2; break;
    default: surf->Release(); tex->Release(); return 0;
    }
    D3DTexture2D* obj = new D3DTexture2D(tex, desc.Width, desc.Height, 0, 0, desc.Format, 4, 1, this);
    obj->SetFormat(value);
    return obj;
}

