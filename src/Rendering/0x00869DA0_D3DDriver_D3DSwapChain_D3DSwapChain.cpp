#include <windows.h>
#include "Graphics/SwapChain.h"  // verified class header (tools/adopt.py)
#include "D3DDriver/D3DResetable.h"  // verified class header (tools/adopt.py)

namespace D3DDriver {

class D3DSwapChain : public Graphics::SwapChain, public D3DResetable {
public:
    D3DSwapChain(IDirect3DSwapChain9* sc, D3DGraphicsDriver* drv, HWND wnd, IDirect3DSurface9* depth, bool flag);
    virtual ~D3DSwapChain();
    virtual bool PresentSurfaceRect(int left, int right, int top, int bottom, HWND hwndOverride);
    virtual bool Present();
    virtual bool BindSwapSurface();
    virtual void SaveToFile();
    virtual void OnDeviceReset();
    virtual void OnDeviceLost(int unused);
    // The base storage unkC and d3dResource occupies +0x10 and +0x14.
    D3DGraphicsDriver* driver2;          // +0x18
    IDirect3DSurface9* backBuffer;       // +0x1c
    IDirect3DSurface9* depthStencil;     // +0x20
    bool hasDepthStencil;                // +0x24
    bool flag25;                         // +0x25
};

}

// FUNCTION: 0x00869DA0
D3DDriver::D3DSwapChain::D3DSwapChain(IDirect3DSwapChain9* sc, D3DGraphicsDriver* drv, HWND wnd, IDirect3DSurface9* depth, bool flag)
    : D3DResetable(drv)
{
    unkC = reinterpret_cast<int>(sc);
    d3dResource = reinterpret_cast<IDirect3DResource9*>(wnd);
    driver2 = drv;
    depthStencil = depth;
    flag25 = flag;
    sc->GetBackBuffer(0, D3DBACKBUFFER_TYPE_MONO, &backBuffer);
    hasDepthStencil = depthStencil != 0;
}
