#include <windows.h>
#include <string.h>

struct IDirect3DSurface9 {
    virtual void vf00();
    virtual void vf04();
    virtual unsigned long __stdcall Release();
    virtual void vf0c();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1c();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2c();
    virtual HRESULT __stdcall GetDesc(void* desc);
};

struct IDirect3DSwapChain9 {
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0c();
    virtual void vf10();
    virtual HRESULT __stdcall GetBackBuffer(unsigned iBackBuffer, int type, IDirect3DSurface9** pp);
};

struct IDirect3DDevice9 {
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0c();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1c();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2c();
    virtual void vf30();
    virtual HRESULT __stdcall CreateAdditionalSwapChain(void* pp, IDirect3DSwapChain9** sc);
    virtual HRESULT __stdcall GetSwapChain(unsigned iSwapChain, IDirect3DSwapChain9** sc);
    virtual void vf3c();
    virtual void vf40();
    virtual void vf44();
    virtual HRESULT __stdcall GetBackBuffer(unsigned iSwapChain, unsigned iBackBuffer, int type, IDirect3DSurface9** surf);
    virtual void vf4c();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5c();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6c();
    virtual void vf70();
    virtual HRESULT __stdcall CreateDepthStencilSurface(unsigned w, unsigned h, int fmt, unsigned ms, unsigned q, int discard, IDirect3DSurface9** surf, HANDLE* shared);
    virtual void vf78();
    virtual void vf7c();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8c();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9c();
    virtual HRESULT __stdcall GetDepthStencilSurface(IDirect3DSurface9** surf);
};

struct D3DPresentParams {
    unsigned BackBufferWidth;
    unsigned BackBufferHeight;
    unsigned BackBufferFormat;
    unsigned BackBufferCount;
    unsigned MultiSampleType;
    unsigned MultiSampleQuality;
    unsigned SwapEffect;
    HWND hDeviceWindow;
    int Windowed;
    int EnableAutoDepthStencil;
    unsigned AutoDepthStencilFormat;
    unsigned Flags;
    unsigned FullScreenRefreshRateInHz;
    unsigned PresentationInterval;
};

struct D3DSurfaceDesc {
    unsigned Format;
    unsigned Type;
    unsigned Usage;
    unsigned Pool;
    unsigned MultiSampleType;
    unsigned MultiSampleQuality;
    unsigned Width;
    unsigned Height;
};

namespace D3DDriver {
class D3DGraphicsDriver {
public:
    char pad0[0x100];
    IDirect3DDevice9* device;   // +0x100
};

class D3DSwapChain {
public:
    void OnDeviceReset(int* target);
    char pad0[0xc];
    IDirect3DSwapChain9* swapChain;   // +0x0c
    HWND hwnd;                        // +0x10
    D3DGraphicsDriver* driver;        // +0x14
    IDirect3DSurface9* backBuffer;    // +0x18
    IDirect3DSurface9* depthStencil;  // +0x1c
    bool hasDepthStencil;             // +0x20
    unsigned char unk21;              // +0x21
};
}

// FUNCTION: 0x00879260
void D3DDriver::D3DSwapChain::OnDeviceReset(int* target)
{
    if (hwnd == 0) {
        IDirect3DSwapChain9* sc = 0;
        driver->device->GetSwapChain(0, &sc);
        swapChain = sc;
        sc->GetBackBuffer(0, 0, &backBuffer);
        driver->device->GetDepthStencilSurface(&depthStencil);
        return;
    }
    {
    RECT rc;
    GetWindowRect(hwnd, &rc);
    int w = rc.right - rc.left;
    int h = rc.bottom - rc.top;

    D3DPresentParams pp;
    memset(&pp, 0, 0x38);
    pp.BackBufferWidth = w;
    pp.BackBufferHeight = h;

    IDirect3DSurface9* surf;
    driver->device->GetBackBuffer(0, 0, 0, &surf);
    D3DSurfaceDesc desc;
    surf->GetDesc(&desc);
    surf->Release();

    pp.BackBufferFormat = desc.Format;
    pp.BackBufferCount = 0;
    pp.MultiSampleType = desc.MultiSampleType;
    pp.MultiSampleQuality = desc.MultiSampleQuality;
    pp.SwapEffect = unk21 == 1 ? 3 : 1;
    pp.Windowed = 1;
    pp.PresentationInterval = 0;
    pp.hDeviceWindow = hwnd;

    if (hasDepthStencil) {
        pp.EnableAutoDepthStencil = 1;
        pp.AutoDepthStencilFormat = 0x4b;
        driver->device->CreateDepthStencilSurface(w, h, 0x4b, desc.MultiSampleType, desc.MultiSampleQuality, 1, &depthStencil, 0);
    }

    IDirect3DSwapChain9* newSc;
    driver->device->CreateAdditionalSwapChain(&pp, &newSc);
    newSc->GetBackBuffer(0, 0, &backBuffer);
    swapChain = newSc;
    }
}
