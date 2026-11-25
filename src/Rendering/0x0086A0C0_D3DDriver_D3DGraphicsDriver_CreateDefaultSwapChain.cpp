#include "D3DDriver/D3DGraphicsDriver.h"
struct IDirect3DSwapChain9;
struct IDirect3DSurface9;

namespace D3DDriver {

class D3DSwapChain {
public:
    int pad0[10];  // 0x28 bytes
    D3DSwapChain(IDirect3DSwapChain9* sc, void* drv, int a2, IDirect3DSurface9* ds, bool p);
};

}

// FUNCTION: 0x0086A0C0
Graphics::SwapChain* D3DDriver::D3DGraphicsDriver::CreateDefaultSwapChain(bool p)
{
    if (device != 0) {
        IDirect3DSwapChain9* sc = 0;
        IDirect3DSurface9* ds;
        ((int (__stdcall*)(void*, unsigned int, IDirect3DSwapChain9**))(*(void***)device)[0x38 / 4])(device, 0, &sc);
        ((int (__stdcall*)(void*, IDirect3DSurface9**))(*(void***)device)[0xa0 / 4])(device, &ds);
        return (Graphics::SwapChain*)new D3DSwapChain(sc, this, 0, ds, p);
    }
    return 0;
}
