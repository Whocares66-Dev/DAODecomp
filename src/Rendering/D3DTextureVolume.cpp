// The original translation unit of the D3D textures, 0x008749C0..0x00876630 (D3DTextureMixIn's destructor, the
// Texture2D/CubeMap/Volume members, the scratch-texture cache), functions in exe order.

#include "PCH/GraphicsPCH.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "D3DDriver/D3DTextureCubeMap.h"
#include "D3DDriver/D3DStateCache.h"
#include "Graphics/MemoryFootprintTally.h"
#include "D3DDriver/D3DTextureVolume.h"
#include "D3DDriver/D3DTexture2D.h"
#include "M2DA.h"
#include "Gff4/StructReader.h"
#include "D3DDriver/ScratchTextureKey.h"
#include <map>

typedef int(__stdcall *CreateCubeTextureFn)(IDirect3DDevice9 *self, unsigned edgeLength, unsigned levels,
                                            unsigned usage, unsigned format, unsigned pool,
                                            IDirect3DCubeTexture9 **ppCubeTexture, void **pSharedHandle);

namespace D3DDriver
{
// FUNCTION: 0x008749C0
inline D3DTextureMixIn::~D3DTextureMixIn()
{
}

} // namespace D3DDriver

typedef void *(__thiscall *ManagerVfn)(void *self);

typedef void(__stdcall *LockFace5Fn)(void *self, unsigned, unsigned, unsigned, unsigned);

typedef void(__stdcall *LockFace6Fn)(void *self, unsigned, unsigned, unsigned, unsigned, unsigned);

__forceinline unsigned CubeFaceFlags(unsigned a)
{
    return ((a & 1) ? 0x2000 : 0) | ((a & 2) ? 0x0010 : 0) | ((a & 4) ? 0x4000 : 0) | ((a & 8) ? 0x8000 : 0) |
           ((a & 0x10) ? 0x1000 : 0) | ((a & 0x20) ? 0x0800 : 0);
}

void D3DDriver::D3DTextureVolume::BindToStageIfValid(int stage)
{
    if (stage >= 0)
    {
        stateCache->SetTexture(stage, GetBaseTexture(), false);
    }
}

// The same code as D3DTextureCubeMap's (0x00874A00, 0x00874A60): the linker
// kept one copy for both tables.
void D3DDriver::D3DTextureVolume::BindToStage(int stage)
{
    stateCache->SetTexture(stage, GetBaseTexture(), false);
}

template __declspec(noinline) std::pair<std::list<ECBase::ECString>::iterator, bool>::pair();

// VC8 passes the result string in the first, hidden stack argument.
typedef ECBase::ECString (Gff4::StructReader::*ReadStringValue)(unsigned int, const ECBase::ECString &);

namespace ECBase
{
template <class T> __forceinline void ECDynArrayResize(std::vector<T> &v, unsigned int n, const Gff4::StructReader *)
{
    v.resize(n, Gff4::StructReader(0, 0, 0));
}
} // namespace ECBase

template void ECBase::ECDynArray<Gff4::StructReader>::Clear(bool);

using namespace D3DDriver;

// From src/Rendering/0x008749D0_D3DDriver_D3DTexture2D_BindToStage.cpp
// FUNCTION: 0x008749D0
void D3DDriver::D3DTexture2D::BindToStage(int stage)
{
    stateCache->SetTexture(stage, GetBaseTexture(), false);
}

// BindToStage and BindToStageIfValid compile the same for D3DTextureVolume
// (D3DTextureVolume.cpp); the linker kept one copy of each for both tables.
// FUNCTION: 0x00874A00
void D3DDriver::D3DTextureCubeMap::BindToStage(int stage)
{
    stateCache->SetTexture(stage, GetBaseTexture(), false);
}

// From src/Rendering/0x00874A30_D3DDriver_D3DTexture2D_BindToStageIfValid.cpp
// FUNCTION: 0x00874A30
void D3DDriver::D3DTexture2D::BindToStageIfValid(int stage)
{
    if (stage >= 0)
    {
        stateCache->SetTexture(stage, GetBaseTexture(), false);
    }
}

// FUNCTION: 0x00874A60
void D3DDriver::D3DTextureCubeMap::BindToStageIfValid(int stage)
{
    if (stage >= 0)
    {
        stateCache->SetTexture(stage, GetBaseTexture(), false);
    }
}

// From src/Rendering/0x00874A90_D3DDriver_D3DTextureVolume_Lock.cpp
// FUNCTION: 0x00874A90
void D3DDriver::D3DTextureVolume::Lock(int level, void *box, void *lockedBox, unsigned int flags)
{
    typedef long(__stdcall * LockBoxFn)(IDirect3DVolumeTexture9 * self, unsigned int level, void *lockedBox, void *box,
                                        unsigned int flags);
    unsigned int esi = (flags & 1) + (flags & 1);
    esi = esi | (flags & 0xc);
    esi = esi * 16;
    IDirect3DVolumeTexture9 *tex = this->d3dTexture;
    esi = esi | (flags & 0x10);
    esi = esi * 4;
    esi = esi | (flags & 0x20);
    esi = esi * 8;
    esi = esi | (flags & 2);
    esi = esi * 8;
    void **vtbl = *(void ***)tex;
    LockBoxFn fn = (LockBoxFn)vtbl[19];
    fn(tex, level, lockedBox, box, esi);
}

// From src/Rendering/0x00874AF0_D3DDriver_D3DTextureVolume_Unlock.cpp
// FUNCTION: 0x00874AF0
void D3DDriver::D3DTextureVolume::Unlock(int level)
{
    typedef long(__stdcall * UnlockBoxFn)(IDirect3DVolumeTexture9 * self, unsigned int level);
    IDirect3DVolumeTexture9 *tex = this->d3dTexture;
    UnlockBoxFn fn = (UnlockBoxFn)(*(void ***)tex)[20];
    fn(tex, level);
}

// From src/Rendering/0x00874B10_D3DDriver_D3DTexture2D_OnDeviceLost.cpp
// FUNCTION: 0x00874B10
void D3DDriver::D3DTexture2D::OnDeviceLost(int unused)
{
    if (deviceTexture != 0)
    {
        deviceTexture->Release();
    }
    deviceTexture = 0;
}

// From src/Rendering/0x00874B30_D3DDriver_D3DTexture2D_ReleaseForReset.cpp
// FUNCTION: 0x00874B30
void D3DDriver::D3DTexture2D::ReleaseForReset(int unused)
{
    if (pool != 1)
    {
        OnDeviceLost(unused);
    }
}

// From src/Rendering/0x00874B40_D3DDriver_D3DTexture2D_CreateDeviceTexture.cpp
// FUNCTION: 0x00874B40
void D3DDriver::D3DTexture2D::CreateDeviceTexture(IDirect3DDevice9 *device, int w, int h)
{
    if (deviceTexture == 0)
    {
        width = w;
        height = h;
        IDirect3DTexture9 *tex;
        device->CreateTexture(w, h, levels, usage, static_cast<D3DFORMAT>(format), D3DPOOL_DEFAULT, &tex, 0);
        deviceTexture = tex;
    }
}

// From
// src/Rendering/0x00874B90_D3DDriver_D3DTextureCubeMap_CreateDeviceTexture.cpp
// FUNCTION: 0x00874B90
void D3DDriver::D3DTextureCubeMap::CreateDeviceTexture(IDirect3DDevice9 *device, int, int)
{
    unsigned lv = levels;
    CreateCubeTextureFn fn = (CreateCubeTextureFn)(*(void ***)device)[25];
    fn(device, edgeLength, lv, usage, format, 0, (IDirect3DCubeTexture9 **)&device, 0);
    deviceTexture = (IDirect3DCubeTexture9 *)device;
}

// From
// src/Rendering/0x00874BD0_D3DDriver_D3DTextureCubeMap_D3DTextureCubeMap.cpp
// FUNCTION: 0x00874BD0
D3DDriver::D3DTextureCubeMap::D3DTextureCubeMap(IDirect3DCubeTexture9 *tex, unsigned edge, unsigned levels,
                                                unsigned usage, unsigned format, int bpp, int pool,
                                                D3DGraphicsDriver *driver)
    : Graphics::TextureCubeMap(), D3DTextureMixIn(driver), D3DResetable(driver)
{
    edgeLength = edge;
    deviceTexture = tex;
    this->usage = usage;
    this->format = format;
    bytesPerPixel = bpp;
    this->pool = pool;
    this->levels = levels;
    RegisterTextureMemory();
}

// From
// src/Rendering/0x00874CA0_D3DDriver_D3DTextureCubeMap_D3DTextureCubeMap.cpp
// FUNCTION: 0x00874CA0
D3DDriver::D3DTextureCubeMap::~D3DTextureCubeMap()
{
    if (deviceTexture)
        deviceTexture->Release();
}

// From src/Rendering/0x00874D40_D3DDriver_D3DTextureCubeMap_OnDeviceLost.cpp
// FUNCTION: 0x00874D40
void D3DDriver::D3DTextureCubeMap::OnDeviceLost(int unused)
{
    if (deviceTexture)
    {
        deviceTexture->Release();
    }
    deviceTexture = 0;
}

// From src/Rendering/0x00874D60_D3DDriver_D3DTexture2D_D3DTexture2D.cpp
// FUNCTION: 0x00874D60
D3DDriver::D3DTexture2D::D3DTexture2D(IDirect3DTexture9 *texture, int width, int height, int levels, unsigned usage,
                                      int format, unsigned bytesPerPixel, int pool, D3DGraphicsDriver *driver)
    : D3DTextureMixIn(driver), D3DResetable(driver)
{
    this->width = width;
    this->height = height;
    deviceTexture = texture;
    this->usage = usage;
    this->format = format;
    this->bytesPerPixel = bytesPerPixel;
    this->pool = pool;
    unk60 = 0;
    unk64 = false;
    this->levels = levels;
    RegisterTextureMemory();
}

// FUNCTION: 0x00874E40
int D3DDriver::D3DTexture2D::GetPool()
{
    return pool;
}

// From src/Rendering/0x00874E50_D3DDriver_D3DTexture2D_HasDeviceTexture.cpp
// FUNCTION: 0x00874E50
bool D3DDriver::D3DTexture2D::HasDeviceTexture()
{
    return deviceTexture ? true : false;
}

// From src/Rendering/0x00874E60_D3DDriver_D3DTexture2D_D3DTexture2D.cpp
// FUNCTION: 0x00874E60
D3DDriver::D3DTexture2D::~D3DTexture2D()
{
    if (deviceTexture != 0)
    {
        deviceTexture->Release();
        deviceTexture = 0;
    }
}

// From src/Rendering/0x00874F00_D3DDriver_D3DTexture2D_GetMemoryFootprint.cpp
// FUNCTION: 0x00874F00
void D3DDriver::D3DTexture2D::GetMemoryFootprint(int *size, int *footprint)
{
    *footprint = 0;
    *size = 0x68;
    int a = GetWidth();
    int b = GetHeight();
    unsigned fmt = format;
    if (fmt == 0x31545844 || fmt == 0x32545844 || fmt == 0x33545844 || fmt == 0x34545844 || fmt == 0x35545844 ||
        fmt == 0x32495441)
    {
        a = a / 4;
        b = b / 4;
    }
    int total = bytesPerPixel * b * a;
    *footprint = total;
    if (levels == 0)
    {
        *footprint = (total * 4) / 3;
        return;
    }
    int div = 1;
    int n = levels - 1;
    while (n != 0)
    {
        div = div * 4;
        *footprint = *footprint + (bytesPerPixel * b * a) / div;
        --n;
    }
}

// From
// src/Rendering/0x00874FE0_D3DDriver_D3DTextureCubeMap_GetMemoryFootprint.cpp
// FUNCTION: 0x00874FE0
void D3DDriver::D3DTextureCubeMap::GetMemoryFootprint(int *a, int *b)
{
    *b = 0;
    *a = 0x54;
    int e = (int)edgeLength;
    if (format == 0x31545844 || format == 0x32545844 || format == 0x33545844 || format == 0x34545844 ||
        format == 0x35545844 || format == 0x32495441)
    {
        e = e / 4;
    }
    int s = bytesPerPixel * e * e * 6;
    *b = s;
    if (levels == 0)
    {
        *b = (s * 4) / 3;
        return;
    }
    int n = (int)levels - 1;
    int div = 1;
    if (n != 0)
    {
        do
        {
            div *= 4;
            *b = *b + (bytesPerPixel * e * e * 6) / div;
        } while (--n != 0);
    }
}

// From
// src/Rendering/0x008750A0_D3DDriver_D3DTextureVolume_GetMemoryFootprint.cpp
// FUNCTION: 0x008750A0
void D3DDriver::D3DTextureVolume::GetMemoryFootprint(int *size, int *footprint)
{
    *footprint = 0;
    *size = 0x54;
    int d = width;
    int w = height;
    int h = depth;
    *footprint = bytesPerPixel * h * w * d;
    if (levels == 0)
    {
        *footprint = (*footprint * 8) / 7;
        return;
    }
    int div = 1;
    for (int i = levels - 1; i != 0; --i)
    {
        div = div * 8;
        int last = (bytesPerPixel * h * w * d) / div;
        *footprint = *footprint + last;
    }
}

// From src/Rendering/0x00875140_D3DDriver_D3DTextureVolume_D3DTextureVolume.cpp
// FUNCTION: 0x00875140
D3DDriver::D3DTextureVolume::D3DTextureVolume(IDirect3DVolumeTexture9 *tex, unsigned width, unsigned height,
                                              unsigned depth, unsigned levels, unsigned format, unsigned elemSize,
                                              D3DGraphicsDriver *gd)
    : Graphics::TextureVolume(), D3DTextureMixIn(gd), D3DResetable(gd)
{
    this->width = width;
    this->height = height;
    this->depth = depth;
    d3dTexture = tex;
    this->format = format;
    bytesPerPixel = elemSize;
    this->levels = levels;
    RegisterTextureMemory();
}

// ECList's cursor read inline: the element at a valid position (checked against
// the head), else the fallback at +0xC.

// FUNCTION: 0x00875210 D3DDriver::D3DTextureVolume::GetHeight
// FUNCTION: 0x00875220
int D3DDriver::D3DTextureVolume::GetBytesPerPixel()
{
    return bytesPerPixel;
}

// From src/Rendering/0x00875230_D3DDriver_D3DTextureVolume_HasDeviceTexture.cpp
// FUNCTION: 0x00875230
bool D3DDriver::D3DTextureVolume::HasDeviceTexture()
{
    return this->d3dTexture ? true : false;
}

// From src/Rendering/0x00875240_D3DDriver_D3DTextureVolume_D3DTextureVolume.cpp
// FUNCTION: 0x00875240
D3DDriver::D3DTextureVolume::~D3DTextureVolume()
{
    if (d3dTexture != 0)
        d3dTexture->Release();
}

// From src/Rendering/0x008752E0_D3DDriver_D3DTextureVolume_OnDeviceLost.cpp
// FUNCTION: 0x008752E0
void D3DDriver::D3DTextureVolume::OnDeviceLost(int unused)
{
    if (d3dTexture)
    {
        d3dTexture->Release();
    }
    d3dTexture = 0;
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

// From
// src/Rendering/0x008760E0_D3DDriver_D3DTexture2D_CollectResourceFootprint.cpp
// FUNCTION: 0x008760E0
void D3DDriver::D3DTexture2D::CollectResourceFootprint(Graphics::MemoryFootprintTally *tally)
{
    int bytes;
    int unused;
    GetMemoryFootprint(&unused, &bytes);
    tally->Add(reinterpret_cast<unsigned int>(deviceTexture), bytes);
}

// From
// src/Rendering/0x00876120_D3DDriver_D3DTextureCubeMap_CollectResourceFootprint.cpp
// FUNCTION: 0x00876120
void D3DDriver::D3DTextureCubeMap::CollectResourceFootprint(Graphics::MemoryFootprintTally *tally)
{
    int a;
    int b;
    GetMemoryFootprint(&a, &b);
    tally->Add(reinterpret_cast<unsigned int>(deviceTexture), b);
}

// From
// src/Rendering/0x00876160_D3DDriver_D3DTextureVolume_CollectResourceFootprint.cpp
// FUNCTION: 0x00876160
void D3DDriver::D3DTextureVolume::CollectResourceFootprint(Graphics::MemoryFootprintTally *tally)
{
    int lo;
    int hi;
    GetMemoryFootprint(&hi, &lo);
    tally->Add(reinterpret_cast<unsigned int>(d3dTexture), lo);
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void D3DDriver::D3DTextureCubeMap::OnDeviceReset(IDirect3DDevice9 *)
{
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void D3DDriver::D3DTextureCubeMap::ReleaseForReset(int)
{
}

// folded in the exe with Stub::GetDword_0x3C (0x004F6A90)
int D3DDriver::D3DTextureCubeMap::GetEdgeLength()
{
    return edgeLength;
}

// folded in the exe with Stub::GetDword_0x50 (0x00875220)
int D3DDriver::D3DTextureCubeMap::GetPool()
{
    return pool;
}

// folded in the exe with Stub::GetDword_0x1C (0x0086A210), through the D3DTextureMixIn subobject
IDirect3DBaseTexture9 *D3DDriver::D3DTextureCubeMap::GetBaseTexture()
{
    return deviceTexture;
}

// From src/Rendering/0x008761A0_D3DDriver_GetScratchTexture.cpp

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

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void D3DDriver::D3DTexture2D::OnDeviceReset(IDirect3DDevice9 *)
{
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void D3DDriver::D3DTextureVolume::OnDeviceReset(IDirect3DDevice9 *)
{
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void D3DDriver::D3DTextureVolume::ReleaseForReset(int)
{
}

// folded in the exe with Stub::GetDword_0x3C (0x004F6A90)
int D3DDriver::D3DTextureVolume::GetWidth()
{
    return width;
}

// folded in the exe with NxConvexForceFieldShapeDesc::isValid (0x008A4B30)
// FUNCTION: 0x008A4B30
bool D3DDriver::D3DTextureCubeMap::HasDeviceTexture()
{
    return deviceTexture ? true : false;
}

// folded in the exe with 0x00424040
int D3DDriver::D3DTexture2D::GetWidth()
{
    return width;
}

// folded in the exe with 0x0052AE60
int D3DDriver::D3DTexture2D::GetBytesPerPixel()
{
    return bytesPerPixel;
}

// FUNCTION: 0x00424060
int D3DDriver::D3DTextureCubeMap::GetBytesPerPixel()
{
    return bytesPerPixel;
}

// folded in the exe with 0x00424040
int D3DDriver::D3DTextureVolume::GetDepth()
{
    return depth;
}

// folded in the exe with Stub::GetDword_0x20 (0x009601A0), through the D3DTextureMixIn subobject
IDirect3DBaseTexture9 *D3DDriver::D3DTexture2D::GetBaseTexture()
{
    return deviceTexture;
}

// folded in the exe with 0x004F6A80
IDirect3DBaseTexture9 *D3DDriver::D3DTextureVolume::GetBaseTexture()
{
    return d3dTexture;
}
