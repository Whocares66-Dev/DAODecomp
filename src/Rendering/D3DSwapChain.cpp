#include "D3DDriver/D3DSwapChain.h"
#include <windows.h>
#include "Graphics/SwapChain.h"
#include "D3DDriver/D3DResetable.h"
#include <d3d9.h>
#include "D3DDriver/D3DGraphicsDriver.h"

inline Graphics::SwapChain::~SwapChain() {}

// From src/Rendering/0x00869DA0_D3DDriver_D3DSwapChain_D3DSwapChain.cpp
// FUNCTION: 0x00869DA0
D3DDriver::D3DSwapChain::D3DSwapChain(IDirect3DSwapChain9* sc, D3DGraphicsDriver* drv, HWND wnd, IDirect3DSurface9* depth, bool flag)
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
    if (depthStencil != 0) {
        depthStencil->Release();
    }
    if (backBuffer != 0) {
        backBuffer->Release();
    }
    if (reinterpret_cast<IDirect3DSwapChain9*>(d3dSwapChain) != 0) {
        reinterpret_cast<IDirect3DSwapChain9*>(d3dSwapChain)->Release();
    }
}

// From src/Rendering/0x00879180_D3DDriver_D3DSwapChain_Present.cpp
// FUNCTION: 0x00879180
bool D3DDriver::D3DSwapChain::Present()
{
    HRESULT hr = this->d3dSwapChain->Present(0, 0, 0, 0, 0);
    if (hr == (HRESULT)0x88760868) return false;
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
    if (hr == D3DERR_DEVICELOST) return false;
    return true;
}

// FUNCTION: 0x00879210
bool D3DDriver::D3DSwapChain::BindSwapSurface()
{
    if (d3dSwapChain == 0) {
        return false;
    }
    driver2->device->SetRenderTarget(0, backBuffer);
    if (depthStencil != 0) {
        driver2->device->SetDepthStencilSurface(depthStencil);
    }
    return true;
}
