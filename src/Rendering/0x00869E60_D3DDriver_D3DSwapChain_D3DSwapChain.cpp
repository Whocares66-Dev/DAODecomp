#include <windows.h>

struct IDirect3DSurface9 {
    virtual void __stdcall QueryInterface();
    virtual void __stdcall AddRef();
    virtual void __stdcall Release();
};

struct IDirect3DSwapChain9 {
    virtual void __stdcall QueryInterface();
    virtual void __stdcall AddRef();
    virtual void __stdcall Release();
    virtual HRESULT __stdcall Present(const RECT* src, const RECT* dest, HWND wnd, const RGNDATA* dirty, DWORD flags);
};

namespace Graphics {
class SwapChain {
public:
    virtual ~SwapChain() {}
    virtual void PresentSurfaceRect();
    virtual bool Present();
    virtual bool BindSwapSurface();
    virtual void SaveToFile();
};
}

namespace D3DDriver {
class D3DGraphicsDriver {
public:
    int pad0[0x40];
};

class D3DResetable {
public:
    virtual void vf00();
    virtual void ReleaseForReset(int arg);
    virtual void OnDeviceReset(int* target);
    virtual void OnDeviceLost(int unused);
    virtual void IsLost();
    ~D3DResetable();
    int pad0[2];
};

class D3DSwapChain : public Graphics::SwapChain, public D3DResetable {
public:
    virtual ~D3DSwapChain();
    virtual void PresentSurfaceRect();
    virtual bool Present();
    virtual bool BindSwapSurface();
    virtual void SaveToFile();
    virtual void OnDeviceReset(int* target);
    virtual void OnDeviceLost(int unused);
    IDirect3DSwapChain9* d3dSwapChain;   // +0x10
    HWND hwnd;                           // +0x14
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
    if (d3dSwapChain != 0) {
        d3dSwapChain->Release();
    }
}
