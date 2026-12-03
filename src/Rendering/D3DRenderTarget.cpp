// The SDK C interface allows the render-target slots to be captured before the surface getter.
#define CINTERFACE
#define COBJMACROS
#include "D3DDriver/D3DRenderTarget.h"
#include <d3d9.h>
#include "D3DDriver/D3DGraphicsDriver.h"
#include "D3DDriver/D3DDisplaySettings.h"
#include "D3DDriver/D3DTexture2D.h"
#include "D3DDriver/D3DTextureCubeMap.h"
#include "D3DDriver/D3DViewport.h"
#include "Renderer/FrameBufferEffects.h"

__forceinline Graphics::RenderTarget::~RenderTarget()
{
}

// FUNCTION: 0x008766C0
D3DDriver::D3DRenderTarget::D3DRenderTarget(IDirect3DSurface9 *colour, IDirect3DSurface9 *depth, bool sharesDepth,
                                            D3DGraphicsDriver *drv, bool isBack, int index)
    : Graphics::RenderTarget(), D3DResetable(drv), isBackBuffer(isBack), backBufferIndex(index),
      depthSurfaceNotOwned(sharesDepth)
{
    widthScale = -1.0f;
    heightScale = -1.0f;
    unk4C = 0;
    depthMode = 0;
    colorSurface = colour;
    depthSurface = depth;

    D3DSURFACE_DESC desc;
    if (colour != 0)
    {
        flags |= 4;
        IDirect3DSurface9_GetDesc(colour, &desc);
        width = desc.Width;
        height = desc.Height;
    }
    if (depthSurface != 0)
    {
        IDirect3DSurface9_GetDesc(depthSurface, &desc);
        D3DFORMAT format = desc.Format;
        if (format == D3DFMT_D15S1 || format == D3DFMT_D24S8 || format == D3DFMT_D24X4S4 || format == D3DFMT_D24FS8)
        {
            flags |= 1;
        }
        if (format == D3DFMT_D16_LOCKABLE || format == D3DFMT_D32 || format == D3DFMT_D15S1 || format == D3DFMT_D24S8 ||
            format == D3DFMT_D24X8 || format == D3DFMT_D24X4S4 || format == D3DFMT_D32F_LOCKABLE ||
            format == D3DFMT_D24FS8 || format == D3DFMT_D16)
        {
            flags |= 2;
        }
        depthFormat = format;
        if (colorSurface == 0)
        {
            width = desc.Width;
            height = desc.Height;
        }
    }
    viewport = driver->CreateViewport();
    D3DVIEWPORT9 currentViewport;
    IDirect3DDevice9_GetViewport(driver->device, &currentViewport);
    static_cast<D3DViewport *>(viewport)->Set(currentViewport.X, currentViewport.Y, width, height, currentViewport.MinZ,
                                              currentViewport.MaxZ);
}

// FUNCTION: 0x00876880
D3DDriver::D3DRenderTarget::D3DRenderTarget(IDirect3DSurface9 *colour, IDirect3DSurface9 *depth, bool sharesDepth,
                                            D3DGraphicsDriver *drv, int mipLevel, D3DTexture2D *tex,
                                            unsigned char useDeviceDepth)
    : Graphics::RenderTarget(), D3DResetable(drv), level((widthScale = -1.0f, heightScale = -1.0f, mipLevel)),
      texture(tex), useDeviceDepthStencil(useDeviceDepth), depthSurfaceNotOwned(sharesDepth)
{
    isTexture2DTarget = 1;
    isBackBuffer = false;
    backBufferIndex = -1;
    unk4C = 0;
    depthMode = 0;
    colorSurface = colour;
    depthSurface = depth;
    if (colour != 0)
    {
        flags |= 4;
    }
    if (depth != 0)
    {
        D3DSURFACE_DESC desc;
        IDirect3DSurface9_GetDesc(depth, &desc);
        D3DFORMAT format = desc.Format;
        if (format == D3DFMT_D15S1 || format == D3DFMT_D24S8 || format == D3DFMT_D24X4S4 || format == D3DFMT_D24FS8)
        {
            flags |= 1;
        }
        if (format == D3DFMT_D16_LOCKABLE || format == D3DFMT_D32 || format == D3DFMT_D15S1 || format == D3DFMT_D24S8 ||
            format == D3DFMT_D24X8 || format == D3DFMT_D24X4S4 || format == D3DFMT_D32F_LOCKABLE ||
            format == D3DFMT_D24FS8 || format == D3DFMT_D16)
        {
            flags |= 2;
        }
        depthFormat = format;
    }
    D3DSURFACE_DESC colourDesc;
    IDirect3DSurface9_GetDesc(colorSurface, &colourDesc);
    width = colourDesc.Width;
    height = colourDesc.Height;
    viewport = driver->CreateViewport();
    D3DVIEWPORT9 currentViewport;
    IDirect3DDevice9_GetViewport(driver->device, &currentViewport);
    static_cast<D3DViewport *>(viewport)->Set(currentViewport.X, currentViewport.Y, width, height, currentViewport.MinZ,
                                              currentViewport.MaxZ);
}

// From src/Rendering/0x00876A50_D3DDriver_D3DRenderTarget_D3DRenderTarget.cpp
// FUNCTION: 0x00876A50
D3DDriver::D3DRenderTarget::~D3DRenderTarget()
{
    Renderer::FrameBufferEffects::ForgetBoundTarget(this);
    if (colorSurface)
    {
        IDirect3DSurface9_Release(colorSurface);
    }
    if (depthSurface)
    {
        IDirect3DSurface9_Release(depthSurface);
    }
    driver->DestroyViewport(viewport);
}

// From src/Rendering/0x00876B00_D3DDriver_D3DRenderTarget_OnDeviceLost.cpp
// FUNCTION: 0x00876B00
void D3DDriver::D3DRenderTarget::OnDeviceLost(int unused)
{
    lost = true;
    if (colorSurface != 0)
    {
        IDirect3DSurface9_Release(colorSurface);
        colorSurface = 0;
    }
    if (depthSurface != 0)
    {
        IDirect3DSurface9_Release(depthSurface);
        depthSurface = 0;
    }
    if (!isBackBuffer && texture != 0)
    {
        static_cast<D3DTexture2D *>(texture)->OnDeviceLost(unused);
    }
}

// FUNCTION: 0x00876D40
void D3DDriver::D3DRenderTarget::CreateCubeFaceTarget(IDirect3DDevice9 *device)
{
    int w = texture->GetEdgeLength();
    int h = texture->GetEdgeLength();
    bool hasDepth = ((flags >> 1) & 1) != 0;
    bool hasStencil = (flags & 1) != 0;
    if (hasDepth || hasStencil)
    {
        IDirect3DDevice9_CreateDepthStencilSurface(device, w, h, depthFormat, D3DMULTISAMPLE_NONE, 0, TRUE,
                                                   &depthSurface, 0);
    }
    static_cast<D3DTextureCubeMap *>(texture)->CreateDeviceTexture(device, w, h);
    IDirect3DCubeTexture9 *cube =
        reinterpret_cast<IDirect3DCubeTexture9 *>(static_cast<D3DTextureCubeMap *>(texture)->GetBaseTexture());
    IDirect3DSurface9 *surface = 0;
    IDirect3DCubeTexture9_GetCubeMapSurface(cube, static_cast<D3DCUBEMAP_FACES>(face), level, &surface);
    colorSurface = surface;
}

// FUNCTION: 0x00876DE0
void D3DDriver::D3DRenderTarget::BindAsRenderTarget(int index, bool colour, bool depth)
{
    if (colour && (static_cast<unsigned char>(flags >> 2) & 1))
    {
        IDirect3DDevice9 *dev = driver->device;
        HRESULT(STDMETHODCALLTYPE * *method)(IDirect3DDevice9 *, DWORD, IDirect3DSurface9 *) =
            &dev->lpVtbl->SetRenderTarget;
        (*method)(dev, index, GetColorSurface());
    }
    if (depth && (static_cast<unsigned char>(flags >> 1) & 1))
    {
        IDirect3DDevice9 *dev = driver->device;
        HRESULT(STDMETHODCALLTYPE * *method)(IDirect3DDevice9 *, IDirect3DSurface9 *) =
            &dev->lpVtbl->SetDepthStencilSurface;
        (*method)(dev, GetDepthSurface());
    }
    if (!(static_cast<unsigned char>(flags >> 1) & 1) && index == 0)
    {
        IDirect3DDevice9_SetDepthStencilSurface(driver->device, 0);
    }
}

// From src/Rendering/0x00876E80_D3DDriver_D3DRenderTarget_MarkUnbound.cpp
// FUNCTION: 0x00876E80
void D3DDriver::D3DRenderTarget::MarkUnbound()
{
    flags = flags & 0xfffffeff;
}

// From
// src/Rendering/0x00876E90_D3DDriver_D3DRenderTarget_GetMemoryFootprint.cpp
// FUNCTION: 0x00876E90
void D3DDriver::D3DRenderTarget::GetMemoryFootprint(int *a, int *b)
{
    *a = 0x58;
    if (depthSurfaceNotOwned)
    {
        *b = 0;
        return;
    }
    *b = GetWidth() * GetHeight() * 4;
}

// FUNCTION: 0x00876F30
void D3DDriver::D3DRenderTarget::OnDeviceReset(IDirect3DDevice9 *device)
{
    if (lost)
    {
        lost = false;
        if (isBackBuffer)
        {
            unsigned char b2 = (unsigned char)((flags >> 2) & 1);
            if (b2 != 0)
            {
                IDirect3DDevice9 *dev = device;
                IDirect3DDevice9_GetBackBuffer(dev, 0, backBufferIndex, D3DBACKBUFFER_TYPE_MONO, &colorSurface);
                D3DSURFACE_DESC desc;
                IDirect3DSurface9_GetDesc(colorSurface, &desc);
                width = desc.Width;
                height = desc.Height;
                D3DDriver::D3DViewport *vp = static_cast<D3DViewport *>(viewport);
                if (vp != 0)
                {
                    vp->Set(vp->GetLeft(), vp->GetTop(), desc.Width, desc.Height, vp->GetY(), vp->GetMax());
                }
            }
            unsigned char b1 = (unsigned char)((flags >> 1) & 1);
            if (b1 != 0 || (static_cast<unsigned char>(flags) & 1) != 0)
            {
                IDirect3DDevice9_GetDepthStencilSurface(device, &depthSurface);
            }
        }
        else
        {
            if (isTexture2DTarget != 0)
            {
                CreateTexture2DTarget(device);
            }
            else
            {
                CreateCubeFaceTarget(device);
            }
        }
    }
}

int Graphics::RenderTarget::GetHeight()
{
    return height;
}

// the exe folds this trivial body with Stub::ReturnTrue (0x004137C0)
bool D3DDriver::D3DRenderTarget::vf18()
{
    return true;
}
