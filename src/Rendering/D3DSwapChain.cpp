#include "D3DDriver/D3DSwapChain.h"
#include <windows.h>
#include "Graphics/SwapChain.h"
#include "D3DDriver/D3DResetable.h"
#include <d3d9.h>
#include "D3DDriver/D3DGraphicsDriver.h"

inline Graphics::SwapChain::~SwapChain()
{
}

// From src/Rendering/0x00869DA0_D3DDriver_D3DSwapChain_D3DSwapChain.cpp
// FUNCTION: 0x00869DA0
D3DDriver::D3DSwapChain::D3DSwapChain(IDirect3DSwapChain9 *sc, D3DGraphicsDriver *drv, HWND wnd,
                                      IDirect3DSurface9 *depth, bool flag)
    : D3DResetable(drv)
{
    d3dSwapChain = sc;
    hwnd = wnd;
    driver2 = drv;
    depthStencil = depth;
    flag25 = flag;
    sc->GetBackBuffer(0, D3DBACKBUFFER_TYPE_MONO, &backBuffer);
    hasDepthStencil = depthStencil != 0;
}

// From src/Rendering/0x00869E60_D3DDriver_D3DSwapChain_D3DSwapChain.cpp
// FUNCTION: 0x00869E60
D3DDriver::D3DSwapChain::~D3DSwapChain()
{
    if (depthStencil != 0)
    {
        depthStencil->Release();
    }
    if (backBuffer != 0)
    {
        backBuffer->Release();
    }
    if (reinterpret_cast<IDirect3DSwapChain9 *>(d3dSwapChain) != 0)
    {
        reinterpret_cast<IDirect3DSwapChain9 *>(d3dSwapChain)->Release();
    }
}

// From src/Rendering/0x00879180_D3DDriver_D3DSwapChain_Present.cpp
// FUNCTION: 0x00879180
bool D3DDriver::D3DSwapChain::Present()
{
    HRESULT hr = this->d3dSwapChain->Present(0, 0, 0, 0, 0);
    if (hr == (HRESULT)0x88760868)
        return false;
    return true;
}

// From src/Rendering/0x008791A0_D3DDriver_D3DSwapChain_PresentSurfaceRect.cpp
// FUNCTION: 0x008791A0
bool D3DDriver::D3DSwapChain::PresentSurfaceRect(int left, int right, int top, int bottom, HWND hwndOverride)
{
    RECT src;
    RECT dst;
    dst.bottom = bottom;
    dst.right = right;
    dst.top = top;
    dst.left = left;
    src.bottom = bottom - top;
    src.top = 0;
    src.left = 0;
    src.right = right - left;
    HRESULT hr = this->d3dSwapChain->Present(&src, &dst, hwndOverride, 0, 0);
    if (hr == D3DERR_DEVICELOST)
        return false;
    return true;
}

// FUNCTION: 0x00879210
bool D3DDriver::D3DSwapChain::BindSwapSurface()
{
    if (d3dSwapChain == 0)
    {
        return false;
    }
    driver2->device->SetRenderTarget(0, backBuffer);
    if (depthStencil != 0)
    {
        driver2->device->SetDepthStencilSurface(depthStencil);
    }
    return true;
}

// FUNCTION: 0x00879260
void D3DDriver::D3DSwapChain::OnDeviceReset(IDirect3DDevice9 *target)
{
    if (hwnd == 0)
    {
        IDirect3DSwapChain9 *sc = 0;
        driver2->device->GetSwapChain(0, &sc);
        d3dSwapChain = sc;
        sc->GetBackBuffer(0, D3DBACKBUFFER_TYPE_MONO, &backBuffer);
        driver2->device->GetDepthStencilSurface(&depthStencil);
        return;
    }
    {
        RECT rc;
        GetWindowRect(hwnd, &rc);
        int w = rc.right - rc.left;
        int h = rc.bottom - rc.top;

        D3DPRESENT_PARAMETERS pp;
        memset(&pp, 0, sizeof(pp));
        pp.BackBufferWidth = w;
        pp.BackBufferHeight = h;

        IDirect3DSurface9 *surf;
        driver2->device->GetBackBuffer(0, 0, D3DBACKBUFFER_TYPE_MONO, &surf);
        D3DSURFACE_DESC desc;
        surf->GetDesc(&desc);
        surf->Release();

        pp.BackBufferFormat = desc.Format;
        pp.BackBufferCount = 0;
        pp.MultiSampleType = desc.MultiSampleType;
        pp.MultiSampleQuality = desc.MultiSampleQuality;
        pp.SwapEffect =
            reinterpret_cast<const unsigned char &>(flag25) == 1 ? D3DSWAPEFFECT_COPY : D3DSWAPEFFECT_DISCARD;
        pp.Windowed = 1;
        pp.PresentationInterval = 0;
        pp.hDeviceWindow = hwnd;

        if (hasDepthStencil)
        {
            pp.EnableAutoDepthStencil = 1;
            pp.AutoDepthStencilFormat = D3DFMT_D24S8;
            driver2->device->CreateDepthStencilSurface(w, h, D3DFMT_D24S8, desc.MultiSampleType,
                                                       desc.MultiSampleQuality, 1, &depthStencil, 0);
        }

        IDirect3DSwapChain9 *newSc;
        driver2->device->CreateAdditionalSwapChain(&pp, &newSc);
        newSc->GetBackBuffer(0, D3DBACKBUFFER_TYPE_MONO, &backBuffer);
        d3dSwapChain = newSc;
    }
}

// FUNCTION: 0x008793F0
void D3DDriver::D3DSwapChain::OnDeviceLost(int unused)
{
    d3dSwapChain->Release();
    d3dSwapChain = 0;
    backBuffer->Release();
    backBuffer = 0;
    IDirect3DSurface9 *s = depthStencil;
    if (s != 0)
    {
        s->Release();
    }
}
