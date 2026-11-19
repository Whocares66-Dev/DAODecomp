#include <windows.h>

struct IDirect3DSwapChain9 {
    virtual void __stdcall QueryInterface();
    virtual void __stdcall AddRef();
    virtual void __stdcall Release();
};

struct IDirect3DSurface9 {
    virtual void __stdcall QueryInterface();
    virtual void __stdcall AddRef();
    virtual void __stdcall Release();
};

namespace D3DDriver {
class D3DSwapChain {
public:
    void OnDeviceLost(int unused);
    int pad0[3];
    IDirect3DSwapChain9* d3dSwapChain;   // +0x0c
    int pad1[2];
    IDirect3DSurface9* unk18;            // +0x18
    IDirect3DSurface9* depthStencil;     // +0x1c
};
}

// FUNCTION: 0x008793F0
void D3DDriver::D3DSwapChain::OnDeviceLost(int unused)
{
    d3dSwapChain->Release();
    d3dSwapChain = 0;
    unk18->Release();
    unk18 = 0;
    IDirect3DSurface9* s = depthStencil;
    if (s != 0) {
        s->Release();
    }
}
