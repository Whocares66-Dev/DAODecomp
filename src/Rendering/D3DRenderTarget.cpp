// The original translation unit of the object 0x008766C0..0x008772A0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

// FLAGS: /O2 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR /IC:/toolchains/dxsdk-nov2007/x/Include
#include "PCH/GraphicsPCH.h"
#include "D3DDriver/D3DRenderTarget.h"
#include "D3DDriver/D3DGraphicsDriver.h"
#include "D3DDriver/D3DDisplaySettings.h"
#include "D3DDriver/D3DTexture2D.h"
#include "D3DDriver/D3DTextureCubeMap.h"
#include "D3DDriver/D3DViewport.h"
#include "ECFileAccess/JPGFileAccess.h"
#include "ECFileAccess/PNGFileAccess.h"
#include "Renderer/FrameBufferEffects.h"
#include "Renderer/IUmbraRenderer.h"
#include <d3d9.h>
#include <d3dx9tex.h>

// FUNCTION: 0x00876630
inline Graphics::RenderTarget::~RenderTarget()
{
}

// From src/Rendering/0x00876680_D3DDriver_ToD3DXImageFileFormat.cpp
// Candidate for 0x00876680 D3DDriver::ToD3DXImageFileFormat.

namespace D3DDriver
{
// Pixel format byte-size table emitted in D3DRenderTarget's .rdata (GOG 0x00B2EA08..0x00B2EAAB, 164 B).
extern const unsigned int s_renderTargetFormatElementSize[41] = {2, 4, 4, 4, 4, 1, 4, 4, 4,  4,  4,  8,  1,  2,
                                                                 2, 2, 4, 4, 8, 2, 4, 4, 8,  16, 16, 16, 16, 4,
                                                                 4, 4, 0, 2, 4, 8, 4, 8, 32, 2,  16, 8,  16};

unsigned ToD3DXImageFileFormat(unsigned format);

} // namespace D3DDriver
// FUNCTION: 0x00876680
unsigned D3DDriver::ToD3DXImageFileFormat(unsigned format)
{
    switch (format)
    {
    case 0:
        return 0;
    case 1:
        return 2;
    case 2:
        return 4;
    case 3:
        return 3;
    case 4:
        return 1;
    default:
        return 0;
    }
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
        colour->GetDesc(&desc);
        width = desc.Width;
        height = desc.Height;
    }
    if (depthSurface != 0)
    {
        depthSurface->GetDesc(&desc);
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
    driver->device->GetViewport(&currentViewport);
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
        depth->GetDesc(&desc);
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
    colorSurface->GetDesc(&colourDesc);
    width = colourDesc.Width;
    height = colourDesc.Height;
    viewport = driver->CreateViewport();
    D3DVIEWPORT9 currentViewport;
    driver->device->GetViewport(&currentViewport);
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
        colorSurface->Release();
    }
    if (depthSurface)
    {
        depthSurface->Release();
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
        colorSurface->Release();
        colorSurface = 0;
    }
    if (depthSurface != 0)
    {
        depthSurface->Release();
        depthSurface = 0;
    }
    if (!isBackBuffer && texture != 0)
    {
        static_cast<D3DTexture2D *>(texture)->OnDeviceLost(unused);
    }
}

// These methods use the SDK C++ interface to preserve VC8's COM call sequence.
// FUNCTION: 0x00876B50
void D3DDriver::D3DRenderTarget::CreateTexture2DTarget(IDirect3DDevice9 *dev)
{
    unsigned w = static_cast<D3DTexture2D *>(texture)->GetWidth();
    unsigned h = static_cast<D3DTexture2D *>(texture)->GetHeight();
    if (widthScale > 0.0f)
    {
        w = static_cast<unsigned>(static_cast<unsigned>(driver->parameterCopy->width) * widthScale);
    }
    if (heightScale > 0.0f)
    {
        h = static_cast<unsigned>(static_cast<unsigned>(driver->parameterCopy->height) * heightScale);
    }
    if (depthMode == 1)
    {
        IDirect3DSurface9 *ds = 0;
        dev->GetDepthStencilSurface(&ds);
        D3DSURFACE_DESC desc;
        ds->GetDesc(&desc);
        if (desc.MultiSampleType != D3DMULTISAMPLE_NONE)
        {
            ds->Release();
            ds = 0;
        }
        depthSurface = ds;
        if (ds)
        {
            flags |= 2;
        }
        else
        {
            flags &= ~2u;
        }
    }
    else
    {
        unsigned t = flags >> 1;
        bool hasDepth = (t & 1) != 0;
        bool hasStencil = (flags & 1) != 0;
        if (hasDepth || hasStencil)
        {
            if (useDeviceDepthStencil != 1)
            {
                dev->CreateDepthStencilSurface(w, h, depthFormat, D3DMULTISAMPLE_NONE, 0, TRUE, &depthSurface, 0);
            }
            else
            {
                dev->GetDepthStencilSurface(&depthSurface);
            }
        }
    }
    static_cast<D3DTexture2D *>(texture)->CreateDeviceTexture(dev, w, h);
    IDirect3DTexture9 *tex = static_cast<IDirect3DTexture9 *>(static_cast<D3DTexture2D *>(texture)->GetBaseTexture());
    IDirect3DSurface9 *out = 0;
    tex->GetSurfaceLevel(level, &out);
    width = w;
    height = h;

    D3DViewport *vp = static_cast<D3DViewport *>(viewport);
    if (vp)
    {
        vp->Set(vp->GetLeft(), vp->GetTop(), w, h, vp->GetY(), vp->GetMax());
    }
    colorSurface = out;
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
        device->CreateDepthStencilSurface(w, h, depthFormat, D3DMULTISAMPLE_NONE, 0, TRUE, &depthSurface, 0);
    }
    static_cast<D3DTextureCubeMap *>(texture)->CreateDeviceTexture(device, w, h);
    IDirect3DCubeTexture9 *cube =
        static_cast<IDirect3DCubeTexture9 *>(static_cast<D3DTextureCubeMap *>(texture)->GetBaseTexture());
    IDirect3DSurface9 *surface = 0;
    cube->GetCubeMapSurface(static_cast<D3DCUBEMAP_FACES>(face), level, &surface);
    colorSurface = surface;
}

static __forceinline IDirect3DDevice9 *GetD3DDevice(D3DDriver::D3DGraphicsDriver *driver)
{
    return driver->device;
}

// FUNCTION: 0x00876DE0
void D3DDriver::D3DRenderTarget::BindAsRenderTarget(int index, bool colour, bool depth)
{
    if (colour && (static_cast<unsigned char>(flags >> 2) & 1))
    {
        GetD3DDevice(driver)->SetRenderTarget(index, GetColorSurface());
    }
    if (depth && (static_cast<unsigned char>(flags >> 1) & 1))
    {
        GetD3DDevice(driver)->SetDepthStencilSurface(GetDepthSurface());
    }
    if (!(static_cast<unsigned char>(flags >> 1) & 1) && index == 0)
    {
        GetD3DDevice(driver)->SetDepthStencilSurface(0);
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
                dev->GetBackBuffer(0, backBufferIndex, D3DBACKBUFFER_TYPE_MONO, &colorSurface);
                D3DSURFACE_DESC desc;
                colorSurface->GetDesc(&desc);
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
                device->GetDepthStencilSurface(&depthSurface);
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

// folded in the exe with Stub::GetDword_0x18 (0x0096BDF0)
int Graphics::RenderTarget::GetWidth()
{
    return width;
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

extern const unsigned int DAT_00AF0448;

extern const unsigned int DAT_00AF0458;

// FUNCTION: 0x00877030
void D3DDriver::D3DRenderTarget::SaveToFile(const wchar_t *path, int format, Graphics::Rect rect,
                                            ECFileAccess::ImageTextInfo *info)
{
    D3DXIMAGE_FILEFORMAT fmt;
    switch (format)
    {
    default:
        fmt = D3DXIFF_BMP;
        break;
    case 0:
        fmt = D3DXIFF_BMP;
        break;
    case 1:
        fmt = D3DXIFF_TGA;
        break;
    case 2:
        fmt = D3DXIFF_DDS;
        break;
    case 3:
        fmt = D3DXIFF_PNG;
        break;
    case 4:
        fmt = D3DXIFF_JPG;
        break;
    }
    if (rect.width > 0 && rect.height > 0)
    {
        RECT r;
        r.top = rect.y;
        r.right = rect.x + rect.width;
        r.left = rect.x;
        r.bottom = rect.y + rect.height;
        D3DXSaveSurfaceToFileW(path, fmt, colorSurface, 0, &r);
    }
    else
    {
        D3DXSaveSurfaceToFileW(path, fmt, colorSurface, 0, 0);
    }
    switch (format)
    {
    case 3: {
        ECFileAccess::PNGFileAccess png(static_cast<const ECBase::ECString &>(path), DAT_00AF0448, DAT_00AF0458, 2);
        if (png.handle != INVALID_HANDLE_VALUE)
        {
            png.WriteDescriptionAndEndChunks();
        }
        break;
    }
    case 4: {
        ECFileAccess::JPGFileAccess jpg(const_cast<ECBase::ECString *>(&static_cast<const ECBase::ECString &>(path)),
                                        (void *)DAT_00AF0448, (void *)DAT_00AF0458, (void *)2);
        if (jpg.handle != INVALID_HANDLE_VALUE)
        {
            jpg.WriteExifIfAny(info);
            jpg.PostScreenshotToOnlineFeatures(info);
        }
        break;
    }
    }
    delete info;
}
