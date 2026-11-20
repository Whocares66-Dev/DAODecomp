#include <windows.h>

struct IDirect3DSurface9 {
    virtual void __stdcall QueryInterface();
    virtual void __stdcall AddRef();
    virtual void __stdcall Release();
};

struct IDirect3DDevice9 {
    virtual void __stdcall QueryInterface();
    virtual void __stdcall AddRef();
    virtual void __stdcall Release();
    virtual void __stdcall slot3();
    virtual void __stdcall slot4();
    virtual void __stdcall slot5();
    virtual void __stdcall slot6();
    virtual void __stdcall slot7();
    virtual void __stdcall slot8();
    virtual void __stdcall slot9();
    virtual void __stdcall slot10();
    virtual void __stdcall slot11();
    virtual void __stdcall slot12();
    virtual void __stdcall slot13();
    virtual void __stdcall slot14();
    virtual void __stdcall slot15();
    virtual void __stdcall slot16();
    virtual void __stdcall slot17();
    virtual void __stdcall slot18();
    virtual void __stdcall slot19();
    virtual void __stdcall slot20();
    virtual void __stdcall slot21();
    virtual void __stdcall slot22();
    virtual void __stdcall slot23();
    virtual void __stdcall slot24();
    virtual void __stdcall slot25();
    virtual void __stdcall slot26();
    virtual void __stdcall slot27();
    virtual void __stdcall slot28();
    virtual void __stdcall slot29();
    virtual void __stdcall slot30();
    virtual void __stdcall slot31();
    virtual void __stdcall slot32();
    virtual void __stdcall slot33();
    virtual void __stdcall slot34();
    virtual void __stdcall slot35();
    virtual void __stdcall slot36();
    virtual HRESULT __stdcall SetRenderTarget(DWORD index, IDirect3DSurface9* surface);
    virtual void __stdcall GetRenderTarget();
    virtual HRESULT __stdcall SetDepthStencilSurface(IDirect3DSurface9* surface);
};

struct IDirect3DSwapChain9 {
    virtual void __stdcall QueryInterface();
    virtual void __stdcall AddRef();
    virtual void __stdcall Release();
    virtual void __stdcall slot3();
    virtual void __stdcall slot4();
    virtual HRESULT __stdcall GetBackBuffer(UINT backBuffer, DWORD type, IDirect3DSurface9** surface);
};

namespace Graphics {
class SwapChain {
public:
    SwapChain() {}
    virtual ~SwapChain();
    virtual void PresentSurfaceRect() = 0;
    virtual bool Present() = 0;
    virtual bool BindSwapSurface() = 0;
    virtual void SaveToFile() = 0;
};
}


namespace D3DDriver {

class D3DGraphicsDriver {
public:
    int pad0[0x40];
    IDirect3DDevice9* device;   // +0x100
};

class D3DResetable {
public:
    D3DResetable(D3DGraphicsDriver* driver);
    virtual ~D3DResetable();
    virtual void ReleaseForReset(int arg);
    virtual void OnDeviceReset(int* target) = 0;
    virtual void OnDeviceLost(int unused) = 0;
    virtual void IsLost();
    D3DGraphicsDriver* driver;
    bool lost;
    bool registered;
};

class D3DSwapChain : public Graphics::SwapChain, public D3DResetable {
public:
    D3DSwapChain(IDirect3DSwapChain9* sc, D3DGraphicsDriver* drv, HWND wnd, IDirect3DSurface9* depth, bool flag);
    virtual ~D3DSwapChain();
    virtual void PresentSurfaceRect();
    virtual bool Present();
    virtual bool BindSwapSurface();
    virtual void SaveToFile();
    virtual void OnDeviceReset(int* target);
    virtual void OnDeviceLost(int unused);
    IDirect3DSwapChain9* d3dSwapChain;   // +0x10
    HWND hwnd;                           // +0x14
    D3DGraphicsDriver* driver2;          // +0x18
    IDirect3DSurface9* backBuffer;       // +0x1c
    IDirect3DSurface9* depthStencil;     // +0x20
    bool hasDepthStencil;                // +0x24
    bool flag25;                         // +0x25
};

}

// FUNCTION: 0x00869DA0
D3DDriver::D3DSwapChain::D3DSwapChain(IDirect3DSwapChain9* sc, D3DGraphicsDriver* drv, HWND wnd, IDirect3DSurface9* depth, bool flag)
    : D3DResetable(drv), hwnd(wnd), flag25(flag), d3dSwapChain(sc), depthStencil(depth), driver2(drv)
{
    sc->GetBackBuffer(0, 0, &backBuffer);
    hasDepthStencil = depthStencil != 0;
}
