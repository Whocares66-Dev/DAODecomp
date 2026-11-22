#include <windows.h>
#include "Graphics/SwapChain.h"  // verified class header (tools/adopt.py)
#include "D3DDriver/D3DResetable.h"  // verified class header (tools/adopt.py)

inline Graphics::SwapChain::~SwapChain() {}

namespace D3DDriver {
class D3DSwapChain : public Graphics::SwapChain, public D3DResetable {
public:
    virtual ~D3DSwapChain();
    virtual bool PresentSurfaceRect(int left, int right, int top, int bottom, HWND hwndOverride);
    virtual bool Present();
    virtual bool BindSwapSurface();
    virtual void SaveToFile();
    virtual void OnDeviceReset();
    virtual void OnDeviceLost(int unused);
    // The verified base covers +0x10 (unkC) and +0x14 (d3dResource).
    D3DGraphicsDriver* driver;           // +0x18
    IDirect3DSurface9* backBuffer;       // +0x1c
    IDirect3DSurface9* depthStencil;     // +0x20
    bool hasDepthStencil;                // +0x24
};
}

// FUNCTION: 0x00869E60
D3DDriver::D3DSwapChain::~D3DSwapChain()
{
    if (depthStencil != 0) {
        depthStencil->Release();
    }
    if (backBuffer != 0) {
        backBuffer->Release();
    }
    if (reinterpret_cast<IDirect3DSwapChain9*>(unkC) != 0) {
        reinterpret_cast<IDirect3DSwapChain9*>(unkC)->Release();
    }
}
