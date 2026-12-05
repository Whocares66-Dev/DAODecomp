// The original translation unit of the object 0x00879750..0x0087A080 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

// FLAGS: /O2 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR /IC:/toolchains/dxsdk-nov2007/x/Include
#include "PCH/GraphicsPCH.h"
#include "D3DDriver/D3DSwapChain.h"
#include <windows.h>
#include "Graphics/SwapChain.h"
#include "D3DDriver/D3DResetable.h"
#include <d3d9.h>
#include "D3DDriver/D3DGraphicsDriver.h"
#include <d3dx9tex.h>
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "D3DDriver/D3DSaveSurfaceTask.h"
#include "Graphics/GraphicsDriver.h"
#include "Multithreading/ThreadManager.h"
#include "ECFileAccess/JPGFileAccess.h"
#include "ECFileAccess/PNGFileAccess.h"
#include "ECFileAccess/ImageTextInfo.h"

inline Graphics::SwapChain::~SwapChain()
{
}

#include "ECFileAccess/FileAccess.h"

extern const unsigned int DAT_00AF0448;

extern const unsigned int DAT_00AF0458;

// The original builds the PNG writer with its destructor inline.
inline ECFileAccess::PNGFileAccess::~PNGFileAccess()
{
}

// FLAGS: /O2 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR /IC:/toolchains/dxsdk-nov2007/x/Include
#include "D3DDriver/D3DVertexDeclaration.h"
#include "D3DDriver/D3DStateCache.h"

namespace D3DDriver
{
struct Entry8
{
    unsigned char b[8];
};

struct CreateDeviceDeclarationElement
{
    int stream;
    int offset;
    int type;
    int usage;
    unsigned char usageIndex;
    unsigned char pad[7];
};

int NextPowerOfTwo(int n);

unsigned ToD3DXImageFileFormat(unsigned format);

} // namespace D3DDriver

// FUNCTION: 0x00879750
void D3DDriver::D3DSwapChain::SaveToFile(const wchar_t *path, int format, int mode, Graphics::Rect region,
                                         ECFileAccess::ImageTextInfo *info, bool async, int deviceFormat)
{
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
                w = (int)(pp.BackBufferWidth *
                          D3DGraphicsDriverManager::Get()->GetCurrentDriver()->GetAspectCorrection());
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
            float ratio = (float)w / (float)h;
            float aspect = (float)pp.BackBufferWidth / (float)pp.BackBufferHeight;
            if (ratio > aspect)
            {
                int crop = (int)(pp.BackBufferWidth / ratio);
                rect.left = 0;
                rect.top = (unsigned)((int)pp.BackBufferHeight - crop) >> 1;
                rect.bottom = pp.BackBufferHeight - rect.top;
                rect.right = pp.BackBufferWidth;
            }
            else
            {
                int crop = (int)(pp.BackBufferHeight * ratio);
                rect.left = (unsigned)((int)pp.BackBufferWidth - crop) >> 1;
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
        D3DXIMAGE_FILEFORMAT fileFormat = static_cast<D3DXIMAGE_FILEFORMAT>(ToD3DXImageFileFormat(format));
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
                (int)(pp.BackBufferWidth * D3DGraphicsDriverManager::Get()->GetCurrentDriver()->GetAspectCorrection());
            rect.bottom = pp.BackBufferHeight;
            D3DXSaveSurfaceToFileW(path, fileFormat, src, 0, &rect);
        }

        switch (format)
        {
        case 3: {
            ECFileAccess::PNGFileAccess file(static_cast<const ECBase::ECString &>(path), DAT_00AF0448, DAT_00AF0458,
                                             2);
            if (file.handle != INVALID_HANDLE_VALUE)
                file.WriteDescriptionAndEndChunks();
            break;
        }
        case 4: {
            ECFileAccess::JPGFileAccess file(
                const_cast<ECBase::ECString *>(&static_cast<const ECBase::ECString &>(path)), (void *)DAT_00AF0448,
                (void *)DAT_00AF0458, (void *)2);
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

// From
// src/Rendering/0x00879D70_D3DDriver_D3DSaveSurfaceTask_ReleaseAndDelete.cpp
// FUNCTION: 0x00879D70
void D3DDriver::D3DSaveSurfaceTask::ReleaseAndDelete()
{
    ECFileAccess::ImageTextInfo *info;
    if (surface != 0)
    {
        surface->Release();
    }
    if (texture != 0)
    {
        texture->Release();
    }
    info = imageTextInfo;
    if (info != 0)
    {
        info->~ImageTextInfo();
        ::operator delete(info);
        imageTextInfo = 0;
    }
    delete this;
}

// From src/Rendering/0x00879DC0_D3DDriver_D3DVertexDeclaration_Bind.cpp
// FUNCTION: 0x00879DC0
void D3DDriver::D3DVertexDeclaration::Bind(D3DStateCache *stateCache)
{
    stateCache->SetVertexDeclaration(d3dDeclaration, false);
}

// From
// src/Rendering/0x00879DE0_D3DDriver_D3DVertexDeclaration_CreateDeviceDeclaration.cpp
// FUNCTION: 0x00879DE0
void D3DDriver::D3DVertexDeclaration::CreateDeviceDeclaration(int *param_1, IDirect3DDevice9 *device)
{
    CreateDeviceDeclarationElement *src = (CreateDeviceDeclarationElement *)param_1;
    CreateDeviceDeclarationElement *s = src;
    unsigned int count = 1;
    while (s->stream != -1)
    {
        ++s;
        ++count;
    }
    Entry8 *arr = new Entry8[count];
    unsigned char *dst = (unsigned char *)arr;
    *(unsigned short *)(dst + count * 8 - 8) = 0xff;
    *(unsigned short *)(dst + count * 8 - 6) = 0;
    dst[count * 8 - 4] = 0x11;
    dst[count * 8 - 3] = 0;
    dst[count * 8 - 2] = 0;
    dst[count * 8 - 1] = 0;
    int n = (int)count - 1;
    if (n > 0)
    {
        unsigned char *d = dst + 4;
        CreateDeviceDeclarationElement *e = src;
        do
        {
            *(short *)(d - 4) = (short)e->stream;
            *(short *)(d - 2) = (short)e->offset;
            d[0] = (unsigned char)CreateDeviceDeclaration::s_elementTypeToD3D[e->type];
            d[1] = 0;
            d[2] = (unsigned char)CreateDeviceDeclaration::s_elementUsageToD3D[e->usage];
            d[3] = e->usageIndex;
            ++e;
            d += 8;
            --n;
        } while (n != 0);
    }
    IDirect3DVertexDeclaration9 *decl;
    device->CreateVertexDeclaration((const D3DVERTEXELEMENT9 *)dst, &decl);
    elements = dst;
    d3dDeclaration = decl;
}

// From
// src/Rendering/0x00879EC0_D3DDriver_D3DVertexDeclaration_OnDeviceReset.cpp
// FUNCTION: 0x00879EC0
void D3DDriver::D3DVertexDeclaration::OnDeviceReset(IDirect3DDevice9 *device)
{
    IDirect3DVertexDeclaration9 *decl;
    device->CreateVertexDeclaration((const D3DVERTEXELEMENT9 *)elements, &decl);
    d3dDeclaration = decl;
}

// From
// src/Rendering/0x00879EF0_D3DDriver_D3DVertexDeclaration_GetMemoryFootprint.cpp
// FUNCTION: 0x00879EF0
void D3DDriver::D3DVertexDeclaration::GetMemoryFootprint(int *bytes, int *other)
{
    *bytes = 0;
    *other = 0;
    *bytes = *bytes + 0x18;
    short *p = (short *)elements;
    short s = *p;
    while (s != 0xff)
    {
        *bytes = *bytes + 8;
        p += 4;
        s = *p;
    }
}

// From
// src/Rendering/0x00879F30_D3DDriver_D3DVertexDeclaration_D3DVertexDeclaration.cpp
// FUNCTION: 0x00879F30
D3DDriver::D3DVertexDeclaration::D3DVertexDeclaration(int *param_1, IDirect3DDevice9 *param_2, void *param_3)
    : D3DResetable(static_cast<D3DGraphicsDriver *>(param_3)), Graphics::IMemoryFootprint()
{
    CreateDeviceDeclaration(param_1, param_2);
}

// From src/Rendering/0x00879FB0_D3DDriver_D3DVertexDeclaration_OnDeviceLost.cpp
// FUNCTION: 0x00879FB0
void D3DDriver::D3DVertexDeclaration::OnDeviceLost(int unused)
{
    d3dDeclaration->Release();
    d3dDeclaration = 0;
}

// From
// src/Rendering/0x00879FE0_D3DDriver_D3DVertexDeclaration_D3DVertexDeclaration.cpp
// FUNCTION: 0x00879FE0
D3DDriver::D3DVertexDeclaration::~D3DVertexDeclaration()
{
    d3dDeclaration->Release();
    ::operator delete(elements);
}

const unsigned int D3DDriver::D3DVertexDeclaration::CreateDeviceDeclaration::s_elementTypeToD3D[18] = {
    0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17};

const unsigned int D3DDriver::D3DVertexDeclaration::CreateDeviceDeclaration::s_elementUsageToD3D[14] = {
    0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13};
