#include "PCH/GraphicsPCH.h"
#include <d3d9.h>
#include <map>
#include "D3DDriver/D3DBatch.h"
#include "D3DDriver/ScratchTextureKey.h"
#include "D3DDriver/D3DTexture2D.h"
#include "D3DDriver/D3DStateCache.h"
#include "Graphics/MemoryFootprintTally.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "D3DDriver/D3DTextureCubeMap.h"
#include "D3DDriver/D3DTextureVolume.h"
#include "Graphics/RenderTarget.h"
#include <math.h>

// From src/Rendering/0x00865230_D3DDriver_GetFormatColorBits.cpp

namespace D3DDriver
{
int GetFormatColorBits(int format);

} // namespace D3DDriver
// FUNCTION: 0x00865230
int D3DDriver::GetFormatColorBits(int format)
{
    switch (format)
    {
    case D3DFMT_R8G8B8:
        return 8;
    case D3DFMT_A8R8G8B8:
        return 8;
    case D3DFMT_X8R8G8B8:
        return 8;
    case D3DFMT_R5G6B5:
        return 5;
    case D3DFMT_X1R5G5B5:
        return 5;
    case D3DFMT_A1R5G5B5:
        return 5;
    case D3DFMT_A4R4G4B4:
        return 4;
    case D3DFMT_R3G3B2:
        return 2;
    case D3DFMT_A8:
        return 0;
    case D3DFMT_A8R3G3B2:
        return 2;
    case D3DFMT_X4R4G4B4:
        return 4;
    case D3DFMT_A2B10G10R10:
        return 10;
    case D3DFMT_A8B8G8R8:
        return 8;
    case D3DFMT_X8B8G8R8:
        return 0;
    case D3DFMT_G16R16:
        return 0;
    case D3DFMT_A2R10G10B10:
        return 10;
    case D3DFMT_A16B16G16R16:
        return 0x10;
    default:
        return 0;
    }
}

// From src/Rendering/0x008652B0_D3DDriver_GetFormatDepthBits.cpp
// Candidate for 0x008652B0 D3DDriver::GetFormatDepthBits.

namespace D3DDriver
{
unsigned GetPrimitiveCount(unsigned count, unsigned primitiveType);

int GetFormatDepthBits(int format);

} // namespace D3DDriver
// FUNCTION: 0x008652B0
int D3DDriver::GetFormatDepthBits(int format)
{
    switch (format)
    {
    case D3DFMT_D32:
    case D3DFMT_D32F_LOCKABLE:
        return 0x20;
    case D3DFMT_D24S8:
    case D3DFMT_D24X8:
    case D3DFMT_D24X4S4:
    case D3DFMT_D24FS8:
        return 0x18;
    case D3DFMT_D16_LOCKABLE:
    case D3DFMT_D16:
        return 0x10;
    case D3DFMT_D15S1:
        return 0xf;
    default:
        return 0;
    }
}

// From src/Rendering/0x00865310_D3DDriver_GetFormatStencilBits.cpp

namespace D3DDriver
{
unsigned GetFormatStencilBits(unsigned format);

} // namespace D3DDriver
// FUNCTION: 0x00865310
unsigned D3DDriver::GetFormatStencilBits(unsigned format)
{
    switch (format)
    {
    case D3DFMT_D16_LOCKABLE:
    case D3DFMT_D32:
    case D3DFMT_D24X8:
    case D3DFMT_D16:
    case D3DFMT_D32F_LOCKABLE:
        return 0;
    case D3DFMT_D15S1:
        return 1;
    case D3DFMT_D24X4S4:
        return 4;
    case D3DFMT_D24S8:
    case D3DFMT_D24FS8:
        return 8;
    case 72:
    case 74:
    case 76:
    case 78:
    case 81:
    default:
        return 0;
    }
}

// From src/Rendering/0x008655B0_D3DDriver_IsShaderModel2Capable.cpp

namespace D3DDriver
{
bool __stdcall IsShaderModel2Capable(IDirect3D9 *d3d, D3DCAPS9 *caps, D3DFORMAT adapterFormat,
                                     D3DFORMAT backBufferFormat, bool windowed);

} // namespace D3DDriver
// FUNCTION: 0x008655B0
bool __stdcall D3DDriver::IsShaderModel2Capable(IDirect3D9 *d3d, D3DCAPS9 *caps, D3DFORMAT adapterFormat,
                                                D3DFORMAT backBufferFormat, bool windowed)
{
    if (caps->VertexShaderVersion < D3DVS_VERSION(2, 0))
        return false;
    if (caps->PixelShaderVersion < D3DPS_VERSION(2, 0))
        return false;
    if (caps->PS20Caps.NumInstructionSlots < 0x80)
        return false;
    d3d->CheckDeviceFormat(caps->AdapterOrdinal, caps->DeviceType, adapterFormat,
                           D3DUSAGE_QUERY_POSTPIXELSHADER_BLENDING, D3DRTYPE_TEXTURE, backBufferFormat);
    return true;
}

// From src/Rendering/0x00865610_D3DDriver_ChooseBehaviorFlags.cpp

namespace D3DDriver
{
class BehaviorOut
{
  public:
    char pad0[0xc];
    unsigned flags; // +0x0c
};

class DeviceCaps
{
  public:
    char pad0[0x1c];
    unsigned caps; // +0x1c
    char pad1[0xa4];
    unsigned swVertexCap; // +0xc4
};

void __stdcall ChooseBehaviorFlags(BehaviorOut *out, DeviceCaps *src);

} // namespace D3DDriver
// FUNCTION: 0x00865610
void __stdcall D3DDriver::ChooseBehaviorFlags(BehaviorOut *out, DeviceCaps *src)
{
    if ((src->caps & D3DDEVCAPS_HWTRANSFORMANDLIGHT) == 0 || src->swVertexCap < D3DVS_VERSION(1, 1))
        out->flags = D3DCREATE_SOFTWARE_VERTEXPROCESSING;
    else
        out->flags = D3DCREATE_HARDWARE_VERTEXPROCESSING;
    if ((src->caps & D3DDEVCAPS_PUREDEVICE) != 0 && (out->flags & D3DCREATE_SOFTWARE_VERTEXPROCESSING) != 0)
        out->flags |= D3DCREATE_PUREDEVICE;
}

// From src/Rendering/0x008699E0_D3DDriver_GetVertexElementTypeSize.cpp
// Candidate for 0x008699E0 D3DDriver::GetVertexElementTypeSize. Check: python
// tools/daocheck.py <this file> Put the declarations it needs above (classes,
// callees, globals), then the function.

namespace D3DDriver
{
int s_vertexElementTypeSizes[17] = {4, 8, 12, 16, 4, 4, 4, 8, 4, 4, 8, 4, 8, 4, 4, 4, 8};

unsigned int GetVertexElementTypeSize(int type);

} // namespace D3DDriver
// From src/Rendering/0x0086E020_D3DDriver_NvapiStatusIsError.cpp
// Candidate for 0x0086E020 D3DDriver::NvapiStatusIsError.

int FUN_00A1E7A4(int status, char *buf);

namespace D3DDriver
{
bool NvapiStatusIsError(int status);

unsigned int VertexElementSizeOf(int type);

} // namespace D3DDriver
// FUNCTION: 0x0086E020
bool D3DDriver::NvapiStatusIsError(int status)
{
    char buf[0x40];
    if (status == 0)
    {
        return false;
    }
    FUN_00A1E7A4(status, buf);
    return true;
}

// From src/Rendering/0x00875300_D3DDriver_ScratchTextureKey_operator.cpp
// FUNCTION: 0x00875300
bool D3DDriver::ScratchTextureKey::operator<(const ScratchTextureKey &o) const
{
    return width < o.width || (width == o.width && height < o.height) ||
           (width == o.width && height == o.height && format < o.format);
}

// From src/Rendering/0x00875700_D3DDriver_ClearScratchTextureCache.cpp
// Candidate for 0x00875700 D3DDriver::ClearScratchTextureCache.

namespace D3DDriver
{
typedef std::map<ScratchTextureKey, IDirect3DTexture9 *> ScratchMap;

ScratchMap g_scratchTextureCache;

void ClearScratchTextureCache();

} // namespace D3DDriver
template <class It> struct ForEachState
{
    It it;
    bool more;
};

namespace D3DDriver
{
typedef std::map<ScratchTextureKey, IDirect3DTexture9 *> ScratchTextureMap;

} // namespace D3DDriver
// Out of line in the exe: find 0x00875690, operator[] 0x00876050.
// FUNCTION: 0x00875690 std::_Tree<std::_Tmap_traits<D3DDriver::ScratchTextureKey,IDirect3DTexture9 *,std::less<D3DDriver::ScratchTextureKey>,std::allocator<std::pair<D3DDriver::ScratchTextureKey const ,IDirect3DTexture9 *> >,0> >::find
template __declspec(noinline) D3DDriver::ScratchTextureMap::iterator D3DDriver::ScratchTextureMap::_Mybase::find(
    const D3DDriver::ScratchTextureKey &key);

// From src/Rendering/0x008761A0_D3DDriver_GetScratchTexture.cpp

namespace D3DDriver
{
extern ScratchTextureMap g_scratchTextureCache; // 0x00C3A1A0

IDirect3DTexture9 *GetScratchTexture(int width, int height, int format, IDirect3DDevice9 *device);

} // namespace D3DDriver
// FUNCTION: 0x00875700
void __cdecl D3DDriver::ClearScratchTextureCache(void)
{
    static IDirect3DTexture9 *s_defaultValue;
    ForEachState<ScratchMap::const_iterator> s;
    if (!g_scratchTextureCache.empty())
    {
        s.it = g_scratchTextureCache.begin();
        s.more = true;
        for (;;)
        {
            IDirect3DTexture9 *const &tex = s.more ? s.it->second : s_defaultValue;
            bool cur = s.more;
            tex->Release();
            if (!cur)
                break;
            ++s.it;
            if (s.it == g_scratchTextureCache.end() || !s.more)
                break;
        }
    }
    g_scratchTextureCache.clear();
}

template __declspec(noinline) IDirect3DTexture9 *&D3DDriver::ScratchTextureMap::operator[](
    const D3DDriver::ScratchTextureKey &key);

// FUNCTION: 0x008761A0
IDirect3DTexture9 *D3DDriver::GetScratchTexture(int width, int height, int format, IDirect3DDevice9 *device)
{
    ScratchTextureKey key;
    key.width = width;
    key.height = height;
    key.format = format;
    if (g_scratchTextureCache.find(key) != g_scratchTextureCache.end())
    {
        return g_scratchTextureCache[key];
    }
    IDirect3DTexture9 *tex;
    device->CreateTexture(width, height, 1, 0, (D3DFORMAT)format, D3DPOOL_SYSTEMMEM, &tex, 0);
    g_scratchTextureCache[key] = tex;
    return tex;
}

namespace D3DDriver
{
inline D3DTextureMixIn::~D3DTextureMixIn()
{
}

} // namespace D3DDriver
__forceinline unsigned CubeFaceFlags(unsigned a)
{
    return ((a & 1) ? 0x2000 : 0) | ((a & 2) ? 0x0010 : 0) | ((a & 4) ? 0x4000 : 0) | ((a & 8) ? 0x8000 : 0) |
           ((a & 0x10) ? 0x1000 : 0) | ((a & 0x20) ? 0x0800 : 0);
}

// From src/Rendering/0x00876250_D3DDriver_D3DTexture2D_LockLevel.cpp
// FUNCTION: 0x00876250
void D3DDriver::D3DTexture2D::LockLevel(int level, const void *rect, Graphics::LockedRect *out, unsigned mask)
{
    if (pool == 0)
    {
        int w = width >> level;
        int h = height >> level;
        if (!((unsigned)w > 0u))
        {
            w = 1;
        }
        if (!((unsigned)h > 0u))
        {
            h = 1;
        }
        D3DGraphicsDriverManager *m = D3DGraphicsDriverManager::Get();
        Graphics::GraphicsDriver *dev = m->GetCurrentDriver();
        IDirect3DDevice9 *d3dDev = static_cast<IDirect3DDevice9 *>(dev->GetDevice());
        IDirect3DTexture9 *scratch = GetScratchTexture(w, h, (int)format, d3dDev);
        unsigned flags = mask & 1;
        flags += flags;
        flags |= mask & 0xc;
        flags = flags * 16;
        flags |= mask & 0x10;
        flags *= 4;
        flags |= mask & 0x20;
        flags *= 8;
        flags |= mask & 2;
        flags *= 8;
        scratch->LockRect(0, (D3DLOCKED_RECT *)out, 0, flags);
        return;
    }
    unsigned flags = mask & 1;
    flags += flags;
    flags |= mask & 0xc;
    flags = flags * 16;
    flags |= mask & 0x10;
    flags *= 4;
    flags |= mask & 0x20;
    flags *= 8;
    flags |= mask & 2;
    flags *= 8;
    deviceTexture->LockRect(level, (D3DLOCKED_RECT *)out, (const RECT *)rect, flags);
}

// From src/Rendering/0x00876350_D3DDriver_D3DTextureCubeMap_LockFace.cpp
// FUNCTION: 0x00876350
void D3DDriver::D3DTextureCubeMap::LockFace(unsigned a1, unsigned a2, unsigned a3, unsigned a4, unsigned a5)
{
    if (pool == 0)
    {
        unsigned size = (unsigned)((int)edgeLength >> (int)a2);
        if (!(size > 0))
        {
            size = 1;
        }
        D3DGraphicsDriverManager *mgr = D3DGraphicsDriverManager::Get();
        Graphics::GraphicsDriver *drv = mgr->GetCurrentDriver();
        IDirect3DDevice9 *d3dDev = static_cast<IDirect3DDevice9 *>(drv->GetDevice());
        IDirect3DTexture9 *tex = GetScratchTexture(size, size, (int)format, d3dDev);
        unsigned f = CubeFaceFlags(a5);
        tex->LockRect(0, (D3DLOCKED_RECT *)a4, 0, f);
        return;
    }
    unsigned f = CubeFaceFlags(a5);
    deviceTexture->LockRect((D3DCUBEMAP_FACES)a1, a2, (D3DLOCKED_RECT *)a4, (const RECT *)a3, f);
}

// From src/Rendering/0x00876450_D3DDriver_D3DTexture2D_UnlockLevel.cpp
// FUNCTION: 0x00876450
void D3DDriver::D3DTexture2D::UnlockLevel(int level)
{
    if (pool == 0)
    {
        int w = width >> level;
        int h = height >> level;
        if ((unsigned)w <= 0)
        {
            w = 1;
        }
        if ((unsigned)h <= 0)
        {
            h = 1;
        }
        D3DGraphicsDriverManager *mgr = D3DGraphicsDriverManager::Get();
        Graphics::GraphicsDriver *a = mgr->GetCurrentDriver();
        IDirect3DDevice9 *dev = static_cast<IDirect3DDevice9 *>(a->GetDevice());
        IDirect3DTexture9 *scratch = GetScratchTexture(w, h, (int)format, dev);
        scratch->UnlockRect(0);
        IDirect3DSurface9 *scratchSurf;
        scratch->GetSurfaceLevel(0, &scratchSurf);
        IDirect3DSurface9 *levelSurf;
        deviceTexture->GetSurfaceLevel(level, &levelSurf);
        dev->UpdateSurface(scratchSurf, 0, levelSurf, 0);
        scratchSurf->Release();
        levelSurf->Release();
    }
    else
    {
        deviceTexture->UnlockRect(level);
    }
}

// From src/Rendering/0x00876530_D3DDriver_D3DTextureCubeMap_UnlockFace.cpp
// FUNCTION: 0x00876530
void D3DDriver::D3DTextureCubeMap::UnlockFace(int face, unsigned level)
{
    if (pool == 0)
    {
        int size = (int)edgeLength >> level;
        if (!((unsigned)size > 0))
        {
            size = 1;
        }
        D3DGraphicsDriverManager *mgr = D3DGraphicsDriverManager::Get();
        Graphics::GraphicsDriver *drv = mgr->GetCurrentDriver();
        IDirect3DDevice9 *dev = static_cast<IDirect3DDevice9 *>(drv->GetDevice());
        IDirect3DTexture9 *scratch = GetScratchTexture(size, size, (int)format, dev);
        scratch->UnlockRect(0);
        IDirect3DSurface9 *scratchSurf;
        scratch->GetSurfaceLevel(0, &scratchSurf);
        IDirect3DSurface9 *cubeSurf;
        deviceTexture->GetCubeMapSurface((D3DCUBEMAP_FACES)face, level, &cubeSurf);
        RECT srcRect;
        srcRect.left = 0;
        srcRect.top = 0;
        POINT destPoint;
        destPoint.x = 0;
        destPoint.y = 0;
        srcRect.right = size;
        srcRect.bottom = size;
        dev->UpdateSurface(scratchSurf, &srcRect, cubeSurf, &destPoint);
        scratchSurf->Release();
        cubeSurf->Release();
    }
    else
    {
        deviceTexture->UnlockRect((D3DCUBEMAP_FACES)face, level);
    }
}

// From src/Rendering/0x00876630_Graphics_RenderTarget_RenderTarget.cpp
// FUNCTION: 0x00876630
inline Graphics::RenderTarget::~RenderTarget()
{
}

#pragma inline_depth(0)
void EmitRenderTargetDestructor(Graphics::RenderTarget *p)
{
    p->Graphics::RenderTarget::~RenderTarget();
}

#pragma inline_depth()
// folded in the exe with Stub::GetDword_0x18 (0x0096BDF0)
int Graphics::RenderTarget::GetWidth()
{
    return width;
}

// folded in the exe with Stub::GetDword_0x20 (0x009601A0), through the D3DTextureMixIn subobject
IDirect3DBaseTexture9 *D3DDriver::D3DTexture2D::GetBaseTexture()
{
    return deviceTexture;
}

// From src/Rendering/0x00876680_D3DDriver_ToD3DXImageFileFormat.cpp
// Candidate for 0x00876680 D3DDriver::ToD3DXImageFileFormat.

namespace D3DDriver
{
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

// From src/Rendering/0x00879430_D3DDriver_NextPowerOfTwo.cpp
// Candidate for 0x00879430 D3DDriver::NextPowerOfTwo.

namespace D3DDriver
{
int NextPowerOfTwo(int n);

} // namespace D3DDriver
// FUNCTION: 0x00879430
int D3DDriver::NextPowerOfTwo(int n)
{
    float a = (float)log((double)n);
    a = a / (float)log(2.0);
    float c = (float)ceil((double)a);
    float r = (float)pow(2.0, (double)c);
    return (int)r;
}
