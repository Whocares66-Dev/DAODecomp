#include <windows.h>

struct IDirect3DDevice9;
struct IDirect3DSurface9;

void* operator_new(unsigned int size);

namespace D3DDriver {

class D3DGraphicsDriver;

class D3DRenderTarget {
public:
    int pad0[0x58 / 4];
    D3DRenderTarget(IDirect3DSurface9* backBuffer, IDirect3DSurface9* depth, int a, D3DGraphicsDriver* driver, int b, int index);
};

class D3DGraphicsDriver {
public:
    int pad0[0x100 / 4];
    IDirect3DDevice9* device;  // +0x100
    D3DRenderTarget* CreateBackBufferRenderTarget(int index, int a2);
};
}

// FUNCTION: 0x00869610
D3DDriver::D3DRenderTarget* D3DDriver::D3DGraphicsDriver::CreateBackBufferRenderTarget(int index, int a2)
{
    IDirect3DSurface9* backBuffer;
    IDirect3DSurface9* depth;
    ((int (__stdcall*)(void*, unsigned int, int, int, IDirect3DSurface9**))(*(void***)device)[0x48 / 4])(device, 0, index, 0, &backBuffer);
    int hr = ((int (__stdcall*)(void*, IDirect3DSurface9**))(*(void***)device)[0xa0 / 4])(device, &depth);
    if (hr == (int)0x88760866)
        depth = 0;
    return new D3DRenderTarget(backBuffer, depth, 1, this, 1, index);
}
