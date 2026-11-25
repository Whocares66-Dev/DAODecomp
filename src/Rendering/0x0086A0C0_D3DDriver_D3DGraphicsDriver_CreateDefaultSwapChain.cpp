#include "D3DDriver/D3DGraphicsDriver.h"
struct IDirect3DSwapChain9;
struct IDirect3DSurface9;

#include "D3DDriver/D3DSwapChain.h"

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
