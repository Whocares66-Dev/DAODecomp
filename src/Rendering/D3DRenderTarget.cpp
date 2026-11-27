#include "D3DDriver/D3DRenderTarget.h"
#include <d3d9.h>
#include "D3DDriver/D3DGraphicsDriver.h"
#include "D3DDriver/D3DTexture2D.h"
#include "D3DDriver/D3DTextureCubeMap.h"
#include "D3DDriver/D3DViewport.h"
#include "Renderer/FrameBufferEffects.h"

__forceinline Graphics::RenderTarget::~RenderTarget() {}

// FUNCTION: 0x008766C0
D3DDriver::D3DRenderTarget::D3DRenderTarget(IDirect3DSurface9* colour, IDirect3DSurface9* depth, bool sharesDepth,
                                        D3DGraphicsDriver* drv, bool isBack, int index)
    : Graphics::RenderTarget(), D3DResetable(drv), isBackBuffer(isBack), backBufferIndex(index),
      depthSurfaceNotOwned(sharesDepth)
{
    unk8 = -1.0f;
    unkC = -1.0f;
    unk4C = 0;
    unk54 = 0;
    colorSurface = colour;
    depthSurface = depth;

    D3DSURFACE_DESC desc;
    if (colour != 0) {
        flags |= 4;
        colour->GetDesc(&desc);
        width = desc.Width;
        height = desc.Height;
    }
    if (depthSurface != 0) {
        depthSurface->GetDesc(&desc);
        D3DFORMAT format = desc.Format;
        if (format == D3DFMT_D15S1 || format == D3DFMT_D24S8 || format == D3DFMT_D24X4S4 || format == D3DFMT_D24FS8) {
            flags |= 1;
        }
        if (format == D3DFMT_D16_LOCKABLE || format == D3DFMT_D32 || format == D3DFMT_D15S1 ||
            format == D3DFMT_D24S8 || format == D3DFMT_D24X8 || format == D3DFMT_D24X4S4 ||
            format == D3DFMT_D32F_LOCKABLE || format == D3DFMT_D24FS8 || format == D3DFMT_D16) {
            flags |= 2;
        }
        depthFormat = format;
        if (colorSurface == 0) {
            width = desc.Width;
            height = desc.Height;
        }
    }
    viewport = driver->CreateViewport();
    D3DVIEWPORT9 currentViewport;
    driver->device->GetViewport(&currentViewport);
    static_cast<D3DViewport*>(viewport)->Set(currentViewport.X, currentViewport.Y, width, height,
                                             currentViewport.MinZ, currentViewport.MaxZ);
}

// FUNCTION: 0x00876880
D3DDriver::D3DRenderTarget::D3DRenderTarget(IDirect3DSurface9* colour, IDirect3DSurface9* depth, bool sharesDepth,
                                        D3DGraphicsDriver* drv, int mipLevel, D3DTexture2D* tex, unsigned char flag)
    : Graphics::RenderTarget(), D3DResetable(drv), level((unk8 = -1.0f, unkC = -1.0f, mipLevel)), texture(tex),
      field_0x50(flag), depthSurfaceNotOwned(sharesDepth)
{
    field_0x3C = 1;
    isBackBuffer = false;
    backBufferIndex = -1;
    unk4C = 0;
    unk54 = 0;
    colorSurface = colour;
    depthSurface = depth;
    if (colour != 0) {
        flags |= 4;
    }
    if (depth != 0) {
        D3DSURFACE_DESC desc;
        depth->GetDesc(&desc);
        D3DFORMAT format = desc.Format;
        if (format == D3DFMT_D15S1 || format == D3DFMT_D24S8 || format == D3DFMT_D24X4S4 || format == D3DFMT_D24FS8) {
            flags |= 1;
        }
        if (format == D3DFMT_D16_LOCKABLE || format == D3DFMT_D32 || format == D3DFMT_D15S1 ||
            format == D3DFMT_D24S8 || format == D3DFMT_D24X8 || format == D3DFMT_D24X4S4 ||
            format == D3DFMT_D32F_LOCKABLE || format == D3DFMT_D24FS8 || format == D3DFMT_D16) {
            flags |= 2;
        }
        depthFormat = format;
    }
    D3DSURFACE_DESC colourDesc;
    colorSurface->GetDesc(&colourDesc);
    width = colourDesc.Width;
    height = colourDesc.Height;
    viewport = driver->CreateViewport();
    D3DVIEWPORT9 currentViewport;
    driver->device->GetViewport(&currentViewport);
    static_cast<D3DViewport*>(viewport)->Set(currentViewport.X, currentViewport.Y, width, height,
                                             currentViewport.MinZ, currentViewport.MaxZ);
}

// From src/Rendering/0x00876A50_D3DDriver_D3DRenderTarget_D3DRenderTarget.cpp
// FUNCTION: 0x00876A50
D3DDriver::D3DRenderTarget::~D3DRenderTarget()
{
    Renderer::FrameBufferEffects::ForgetBoundTarget(this);
    if (colorSurface) {
        colorSurface->Release();
    }
    if (depthSurface) {
        depthSurface->Release();
    }
    driver->DestroyViewport(viewport);
}

// From src/Rendering/0x00876B00_D3DDriver_D3DRenderTarget_OnDeviceLost.cpp
// FUNCTION: 0x00876B00
void D3DDriver::D3DRenderTarget::OnDeviceLost(int unused)
{
    lost = true;
    if (colorSurface != 0) {
        colorSurface->Release();
        colorSurface = 0;
    }
    if (depthSurface != 0) {
        depthSurface->Release();
        depthSurface = 0;
    }
    if (!isBackBuffer && texture != 0) {
        static_cast<D3DTexture2D*>(texture)->OnDeviceLost(unused);
    }
}

// FUNCTION: 0x00876D40
void D3DDriver::D3DRenderTarget::CreateCubeFaceTarget(IDirect3DDevice9* device)
{
    int w = texture->GetEdgeLength();
    int h = texture->GetEdgeLength();
    bool hasDepth = ((flags >> 1) & 1) != 0;
    bool hasStencil = (flags & 1) != 0;
    if (hasDepth || hasStencil) {
        device->CreateDepthStencilSurface(w, h, depthFormat, D3DMULTISAMPLE_NONE, 0, TRUE, &depthSurface, 0);
    }
    static_cast<D3DTextureCubeMap*>(texture)->CreateDeviceTexture(device, w, h);
    IDirect3DCubeTexture9* cube =
        static_cast<IDirect3DCubeTexture9*>(static_cast<D3DTextureCubeMap*>(texture)->GetBaseTexture());
    IDirect3DSurface9* surface = 0;
    cube->GetCubeMapSurface(static_cast<D3DCUBEMAP_FACES>(face), level, &surface);
    colorSurface = surface;
}

// From src/Rendering/0x00876E80_D3DDriver_D3DRenderTarget_MarkUnbound.cpp
// FUNCTION: 0x00876E80
void D3DDriver::D3DRenderTarget::MarkUnbound()
{
    flags = flags & 0xfffffeff;
}

// From src/Rendering/0x00876E90_D3DDriver_D3DRenderTarget_GetMemoryFootprint.cpp
// FUNCTION: 0x00876E90
void D3DDriver::D3DRenderTarget::GetMemoryFootprint(int* a, int* b)
{
    *a = 0x58;
    if (depthSurfaceNotOwned) {
        *b = 0;
        return;
    }
    *b = vf04() * vf08() * 4;
}
