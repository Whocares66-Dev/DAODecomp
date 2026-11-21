#include <d3d9.h>

void* __cdecl memset(void* dst, int value, unsigned int count);
void* __cdecl operator_new(unsigned int size);

namespace D3DDriver {

class D3DGraphicsDriver;

class D3DSwapChain {
public:
    int pad0[0x28 / 4];
    D3DSwapChain(IDirect3DSwapChain9* sc, D3DGraphicsDriver* drv, HWND hwnd, IDirect3DSurface9* depth, bool flag);
};

class D3DGraphicsDriver {
public:
    int pad0[0x100 / 4];
    IDirect3DDevice9* device;  // +0x100
    D3DSwapChain* CreateSwapChain(HWND hwnd, int p2, int p3, bool p4, int p5, bool p6);
};

}

// FUNCTION: 0x00869F30
D3DDriver::D3DSwapChain* D3DDriver::D3DGraphicsDriver::CreateSwapChain(HWND hwnd, int p2, int p3, bool p4, int p5, bool p6)
{
    D3DSURFACE_DESC desc;
    D3DPRESENT_PARAMETERS pp;
    IDirect3DSwapChain9* swap;
    memset(&pp, 0, 0x38);
    IDirect3DDevice9* dev = device;
    int width = p2;
    int height = p3;
    IDirect3DSurface9* backBuffer;
    IDirect3DSurface9* depth;
    pp.BackBufferWidth = width;
    pp.BackBufferHeight = height;
    dev->GetBackBuffer(0, 0, D3DBACKBUFFER_TYPE_MONO, &backBuffer);
    backBuffer->GetDesc((D3DSURFACE_DESC*)&desc);
    backBuffer->Release();
    pp.BackBufferFormat = desc.Format;
    pp.BackBufferCount = 0;
    pp.MultiSampleType = desc.MultiSampleType;
    pp.MultiSampleQuality = desc.MultiSampleQuality;
    int effect = (p6 == 1) * 2 + 1;
    pp.hDeviceWindow = hwnd;
    pp.PresentationInterval = 0;
    depth = 0;
    pp.SwapEffect = (D3DSWAPEFFECT)effect;
    pp.Windowed = 1;
    if ((char)(int)p4 != 0) {
        pp.EnableAutoDepthStencil = 1;
        pp.AutoDepthStencilFormat = D3DFMT_D24S8;
        device->CreateDepthStencilSurface(width, height, D3DFMT_D24S8, (D3DMULTISAMPLE_TYPE)desc.MultiSampleType, desc.MultiSampleQuality, TRUE, &depth, 0);
    }
    device->CreateAdditionalSwapChain((D3DPRESENT_PARAMETERS*)&pp, &swap);
    return new D3DDriver::D3DSwapChain(swap, this, hwnd, depth, p6);
}

