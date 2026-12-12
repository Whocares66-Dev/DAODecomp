// The original translation unit of the object 0x00879150..0x00879DB0 (tools/tu_map.py), functions in exe order.

// FLAGS: /O2 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR /IC:/toolchains/dxsdk-nov2007/x/Include
#include "PCH/GraphicsPCH.h"
#include "D3DDriver/D3DSaveSurfaceTask.h"
#include "ECFileAccess/FileAccess.h"
#include "ECFileAccess/PNGFileAccess.h"
#include "ECFileAccess/JPGFileAccess.h"
#include <d3dx9tex.h>
#include <math.h>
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

extern const unsigned int DAT_00AF0448;
extern const unsigned int DAT_00AF0458;

namespace D3DDriver
{
D3DXIMAGE_FILEFORMAT ToD3DXImageFileFormat(int format);
} // namespace D3DDriver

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
    if (hr == D3DERR_DEVICELOST)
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
        pp.SwapEffect = flag25 == 1 ? D3DSWAPEFFECT_COPY : D3DSWAPEFFECT_DISCARD;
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
void D3DDriver::D3DSwapChain::OnDeviceLost(IDirect3DDevice9 *)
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
// FUNCTION: 0x00879430
int NextPowerOfTwo(int n)
{
    const float logN = log(static_cast<double>(n));
    const float logTwo = log(2.0);
    const float exponent = logN / logTwo;
    const float rounded = ceil(static_cast<double>(exponent));
    const float power = pow(2.0, static_cast<double>(rounded));
    return static_cast<int>(power);
}
} // namespace D3DDriver

// FUNCTION: 0x008794A0
D3DDriver::D3DSaveSurfaceTask::D3DSaveSurfaceTask()
    : Multithreading::Task(3), imageFormat(0), fileName(), surface(0), texture(0), imageTextInfo(0)
{
}

namespace D3DDriver
{
class __declspec(novtable) D3DSaveSurfaceTask;
}

// FUNCTION: 0x00879510
D3DDriver::D3DSaveSurfaceTask::~D3DSaveSurfaceTask()
{
}

// FUNCTION: 0x00879580
int D3DDriver::D3DSaveSurfaceTask::Execute(float unused)
{
    D3DXIMAGE_FILEFORMAT fmt;
    switch (imageFormat)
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
    if (surface)
    {
        D3DXSaveSurfaceToFileW(fileName.c_str(), fmt, surface, 0, 0);
    }
    else
    {
        D3DXSaveTextureToFileW(fileName.c_str(), fmt, texture, 0);
    }
    switch (imageFormat)
    {
    case 3: {
        ECFileAccess::PNGFileAccess png(fileName, DAT_00AF0448, DAT_00AF0458, 2);
        if (png.handle != INVALID_HANDLE_VALUE)
        {
            png.WriteDescriptionAndEndChunks();
        }
        break;
    }
    case 4: {
        ECFileAccess::JPGFileAccess jpg(fileName, DAT_00AF0448, DAT_00AF0458, 2);
        if (jpg.handle != INVALID_HANDLE_VALUE)
        {
            jpg.WriteExifIfAny(imageTextInfo);
            jpg.PostScreenshotToOnlineFeatures(imageTextInfo);
        }
        break;
    }
    }
    ReleaseAndDelete();
    return 3;
}

static const D3DFORMAT s_formatToD3D[] = {D3DFMT_INDEX16,
                                          D3DFMT_INDEX32,
                                          D3DFMT_R8G8B8,
                                          D3DFMT_A8R8G8B8,
                                          D3DFMT_X8R8G8B8,
                                          D3DFMT_A8,
                                          D3DFMT_A2B10G10R10,
                                          D3DFMT_A8B8G8R8,
                                          D3DFMT_X8B8G8R8,
                                          D3DFMT_G16R16,
                                          D3DFMT_A2R10G10B10,
                                          D3DFMT_A16B16G16R16,
                                          D3DFMT_L8,
                                          D3DFMT_L16,
                                          D3DFMT_A8L8,
                                          D3DFMT_V8U8,
                                          D3DFMT_Q8W8V8U8,
                                          D3DFMT_V16U16,
                                          D3DFMT_Q16W16V16U16,
                                          D3DFMT_CxV8U8,
                                          D3DFMT_X8L8V8U8,
                                          D3DFMT_A2W10V10U10,
                                          D3DFMT_DXT1,
                                          D3DFMT_DXT2,
                                          D3DFMT_DXT3,
                                          D3DFMT_DXT4,
                                          D3DFMT_DXT5,
                                          D3DFMT_D32,
                                          D3DFMT_D24S8,
                                          D3DFMT_D24X8,
                                          D3DFMT_VERTEXDATA,
                                          D3DFMT_R16F,
                                          D3DFMT_G16R16F,
                                          D3DFMT_A16B16G16R16F,
                                          D3DFMT_R32F,
                                          D3DFMT_G32R32F,
                                          D3DFMT_A32B32G32R32F,
                                          D3DFMT_A4R4G4B4,
                                          D3DFMT_FORCE_DWORD,
                                          D3DFMT_FORCE_DWORD,
                                          static_cast<D3DFORMAT>(MAKEFOURCC('A', 'T', 'I', '2'))};

// FUNCTION: 0x00879750
void D3DDriver::D3DSwapChain::SaveToFile(const wchar_t *path, int format, int mode, Graphics::Rect region,
                                         ECFileAccess::ImageTextInfo *info, bool async, int deviceFormat)
{

    RECT rect;
    if (async)
    {
        D3DPRESENT_PARAMETERS pp;
        d3dSwapChain->GetPresentParameters(&pp);
        int h, w;
        switch (mode)
        {
        default:
            if (region.width <= 0 || region.height <= 0)
            {
                w = pp.BackBufferWidth * D3DGraphicsDriverManager::Get()->GetCurrentDriver()->GetAspectCorrection();
                h = pp.BackBufferHeight;
            }
            else
            {
                w = region.width;
                h = region.height;
            }
            break;
        case 1:
            w = 436;
            h = 256;
            break;
        }

        int textureWidth;
        D3DFORMAT surfaceFormat;
        int powerHeight = NextPowerOfTwo(h);
        int powerWidth = NextPowerOfTwo(w);
        int textureHeight = h;
        D3DFORMAT backFormat = pp.BackBufferFormat;
        if (deviceFormat != -1)
            backFormat = s_formatToD3D[deviceFormat];
        textureWidth = powerWidth;
        surfaceFormat = backFormat;
        if (format == 3)
        {
            surfaceFormat = D3DFMT_X8R8G8B8;
            textureWidth = w;
        }
        else if (format == 2)
        {
            textureHeight = powerHeight;
        }
        else
        {
            textureWidth = w;
        }

        IDirect3DTexture9 *texture;
        IDirect3DDevice9 *device = driver2->device;
        D3DXCreateTexture(device, textureWidth, textureHeight, 1, D3DUSAGE_RENDERTARGET, surfaceFormat, D3DPOOL_DEFAULT,
                          &texture);
        IDirect3DSurface9 *dst, *src;
        texture->GetSurfaceLevel(0, &dst);
        driver2->device->GetBackBuffer(0, 0, D3DBACKBUFFER_TYPE_MONO, &src);

        rect.left = 0;
        rect.top = 0;
        rect.right = 0;
        rect.bottom = 0;
        RECT *sourceRect = 0;
        if (region.width > 0 && region.height > 0)
        {
            region.width += region.x;
            rect.top = region.y;
            rect.left = region.x;
            rect.right = region.width;
            rect.bottom = region.y + region.height;
            sourceRect = &rect;
        }
        else if (mode)
        {
            float ratio = static_cast<float>(w) / h;
            float aspect = static_cast<float>(pp.BackBufferWidth) / pp.BackBufferHeight;
            if (ratio > aspect)
            {
                int crop = pp.BackBufferWidth / ratio;
                rect.left = 0;
                rect.top = (pp.BackBufferHeight - crop) / 2;
                rect.bottom = pp.BackBufferHeight - rect.top;
                rect.right = pp.BackBufferWidth;
            }
            else
            {
                int crop = pp.BackBufferHeight * ratio;
                rect.left = (pp.BackBufferWidth - crop) / 2;
                rect.right = pp.BackBufferWidth - rect.left;
                rect.top = 0;
                rect.bottom = pp.BackBufferHeight;
            }
            sourceRect = &rect;
        }

        driver2->device->StretchRect(src, sourceRect, dst, 0, D3DTEXF_NONE);
        IDirect3DTexture9 *compressed = 0;
        if (format == 2)
        {
            IDirect3DDevice9 *compressionDevice = driver2->device;
            D3DXCreateTexture(compressionDevice, powerWidth, powerHeight, 1, D3DUSAGE_DYNAMIC, D3DFMT_DXT1,
                              D3DPOOL_DEFAULT, &compressed);
            IDirect3DSurface9 *compressedSurface;
            compressed->GetSurfaceLevel(0, &compressedSurface);
            D3DXLoadSurfaceFromSurface(compressedSurface, 0, 0, dst, 0, 0, D3DX_FILTER_NONE, 0);
            compressedSurface->Release();
            texture->Release();
        }
        dst->Release();
        src->Release();

        D3DSaveSurfaceTask *task = new D3DSaveSurfaceTask;
        task->Initialize(path, format, compressed ? compressed : texture);
        task->imageTextInfo = info;
        Multithreading::ThreadManager::Get()->QueueTask(task, 0);
    }
    else
    {
        D3DPRESENT_PARAMETERS pp;
        d3dSwapChain->GetPresentParameters(&pp);
        IDirect3DSurface9 *src;
        driver2->device->GetBackBuffer(0, 0, D3DBACKBUFFER_TYPE_MONO, &src);
        D3DXIMAGE_FILEFORMAT fileFormat = ToD3DXImageFileFormat(format);
        if (region.width > 0 && region.height > 0)
        {
            const int top = region.y;
            rect.top = top;
            // VC8 reads x once here and keeps it live through the final store to rect.left.
            const int left = static_cast<const volatile int &>(region.x);
            const int right = region.width + left;
            rect.bottom = top + region.height;
            rect.right = right;
            rect.left = left;
            D3DXSaveSurfaceToFileW(path, fileFormat, src, 0, &rect);
        }
        else
        {
            rect.left = 0;
            rect.top = 0;
            rect.right =
                pp.BackBufferWidth * D3DGraphicsDriverManager::Get()->GetCurrentDriver()->GetAspectCorrection();
            rect.bottom = pp.BackBufferHeight;
            D3DXSaveSurfaceToFileW(path, fileFormat, src, 0, &rect);
        }

        switch (format)
        {
        case 3: {
            ECFileAccess::PNGFileAccess file(path, DAT_00AF0448, DAT_00AF0458, 2);
            if (file.handle != INVALID_HANDLE_VALUE)
                file.WriteDescriptionAndEndChunks();
            break;
        }
        case 4: {
            ECFileAccess::JPGFileAccess file(path, DAT_00AF0448, DAT_00AF0458, 2);
            if (file.handle != INVALID_HANDLE_VALUE)
            {
                file.WriteExifIfAny(info);
                file.PostScreenshotToOnlineFeatures(info);
            }
            break;
        }
        }
        src->Release();
        delete info;
    }
}

// FUNCTION: 0x00879D70
void D3DDriver::D3DSaveSurfaceTask::ReleaseAndDelete()
{
    if (surface != 0)
    {
        surface->Release();
    }
    if (texture != 0)
    {
        texture->Release();
    }
    if (imageTextInfo != 0)
    {
        delete imageTextInfo;
        imageTextInfo = 0;
    }
    delete this;
}
