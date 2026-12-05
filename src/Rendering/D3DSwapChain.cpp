// The original translation unit of the object 0x00879150..0x00879430 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

// FLAGS: /O2 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR /IC:/toolchains/dxsdk-nov2007/x/Include
#include "PCH/GraphicsPCH.h"
#include "D3DDriver/D3DSaveSurfaceTask.h"
#include "ECFileAccess/FileAccess.h"
#include "ECFileAccess/PNGFileAccess.h"
#include "ECFileAccess/JPGFileAccess.h"
#include <d3dx9tex.h>

extern const unsigned int DAT_00AF0448;

extern const unsigned int DAT_00AF0458;

// The original builds the PNG writer with its destructor inline.
inline ECFileAccess::PNGFileAccess::~PNGFileAccess()
{
}

// FLAGS: /O2 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR /IC:/toolchains/dxsdk-nov2007/x/Include
#include "D3DDriver/D3DSwapChain.h"
#include <windows.h>
#include "Graphics/SwapChain.h"
#include "D3DDriver/D3DResetable.h"
#include <d3d9.h>
#include "D3DDriver/D3DGraphicsDriver.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "Graphics/GraphicsDriver.h"
#include "Multithreading/ThreadManager.h"
#include "ECFileAccess/ImageTextInfo.h"

inline Graphics::SwapChain::~SwapChain()
{
}

// From src/Rendering/0x00879150_D3DDriver_D3DSaveSurfaceTask_Initialize.cpp
// FUNCTION: 0x00879150
void D3DDriver::D3DSaveSurfaceTask::Initialize(const wchar_t *fileName, int imageFormat, IDirect3DTexture9 *texture)
{
    this->imageFormat = imageFormat;
    this->fileName.Assign(fileName);
    this->surface = 0;
    this->texture = texture;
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

namespace D3DDriver
{
int NextPowerOfTwo(int n);

unsigned ToD3DXImageFileFormat(unsigned format);
} // namespace D3DDriver
