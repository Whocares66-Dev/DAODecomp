// FLAGS: /O2 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR /IC:/toolchains/dxsdk-nov2007/x/Include
#include "D3DDriver/D3DRenderTarget.h"
#include "D3DDriver/D3DDisplaySettings.h"
#include "D3DDriver/D3DGraphicsDriver.h"
#include "D3DDriver/D3DTexture2D.h"
#include "D3DDriver/D3DViewport.h"
#include "ECFileAccess/JPGFileAccess.h"
#include "ECFileAccess/PNGFileAccess.h"
#include <d3dx9tex.h>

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

extern const unsigned int DAT_00AF0448;
extern const unsigned int DAT_00AF0458;

inline ECFileAccess::PNGFileAccess::~PNGFileAccess()
{
}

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
        ECFileAccess::PNGFileAccess png(const_cast<ECBase::ECString *>(&static_cast<const ECBase::ECString &>(path)),
                                        (void *)DAT_00AF0448, (void *)DAT_00AF0458, (void *)2);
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
