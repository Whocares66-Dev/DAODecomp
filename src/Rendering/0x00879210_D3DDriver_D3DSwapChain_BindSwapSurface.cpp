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

namespace D3DDriver {

class D3DGraphicsDriver {
public:
    int pad0[0x40];
    IDirect3DDevice9* device;   // +0x100
};

class D3DSwapChain {
public:
    int pad0[4];
    void* d3dSwapChain;         // +0x10
    int pad1;                   // +0x14
    D3DGraphicsDriver* driver;  // +0x18
    IDirect3DSurface9* backBuffer;   // +0x1c
    IDirect3DSurface9* depthStencil; // +0x20
    bool BindSwapSurface();
};

}

// FUNCTION: 0x00879210
bool D3DDriver::D3DSwapChain::BindSwapSurface()
{
    if (d3dSwapChain == 0) {
        return false;
    }
    driver->device->SetRenderTarget(0, backBuffer);
    if (depthStencil != 0) {
        driver->device->SetDepthStencilSurface(depthStencil);
    }
    return true;
}
