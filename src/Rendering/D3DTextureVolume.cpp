// The original translation unit of the D3D textures, 0x008749C0..0x00876630 (D3DTextureMixIn's destructor, the
// Texture2D/CubeMap/Volume members, the scratch-texture cache), functions in exe order.

#include "PCH/GraphicsPCH.h"

#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "D3DDriver/D3DStateCache.h"
#include "D3DDriver/D3DTexture2D.h"
#include "D3DDriver/D3DTextureCubeMap.h"
#include "D3DDriver/D3DTextureVolume.h"
#include "D3DDriver/ScratchTextureKey.h"
#include "Graphics/MemoryFootprintTally.h"
#include "Map.h"

namespace D3DDriver
{
inline D3DTextureMixIn::D3DTextureMixIn(D3DGraphicsDriver *d) : driver(d), stateCache(&d->stateCache)
{
}

// FUNCTION: 0x008749C0
inline D3DTextureMixIn::~D3DTextureMixIn()
{
}

inline unsigned TextureLockFlags(unsigned flags)
{
    return ((flags & 1) ? D3DLOCK_DISCARD : 0) | ((flags & 2) ? D3DLOCK_READONLY : 0) |
           ((flags & 4) ? D3DLOCK_DONOTWAIT : 0) | ((flags & 8) ? D3DLOCK_NO_DIRTY_UPDATE : 0) |
           ((flags & 0x10) ? D3DLOCK_NOOVERWRITE : 0) | ((flags & 0x20) ? D3DLOCK_NOSYSLOCK : 0);
}

} // namespace D3DDriver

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
    d3dTexture->LockBox(level, static_cast<D3DLOCKED_BOX *>(lockedBox), static_cast<const D3DBOX *>(box),
                        TextureLockFlags(flags));
}

// From src/Rendering/0x00874AF0_D3DDriver_D3DTextureVolume_Unlock.cpp
// FUNCTION: 0x00874AF0
void D3DDriver::D3DTextureVolume::Unlock(int level)
{
    d3dTexture->UnlockBox(level);
}

// From src/Rendering/0x00874B10_D3DDriver_D3DTexture2D_OnDeviceLost.cpp
// FUNCTION: 0x00874B10
void D3DDriver::D3DTexture2D::OnDeviceLost(IDirect3DDevice9 *)
{
    if (deviceTexture != 0)
    {
        deviceTexture->Release();
    }
    deviceTexture = 0;
}

// From src/Rendering/0x00874B30_D3DDriver_D3DTexture2D_ReleaseForReset.cpp
// FUNCTION: 0x00874B30
void D3DDriver::D3DTexture2D::ReleaseForReset(IDirect3DDevice9 *device)
{
    if (pool != D3DPOOL_MANAGED)
    {
        OnDeviceLost(device);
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
        device->CreateTexture(w, h, levels, usage, format, D3DPOOL_DEFAULT, &tex, 0);
        deviceTexture = tex;
    }
}

// From
// src/Rendering/0x00874B90_D3DDriver_D3DTextureCubeMap_CreateDeviceTexture.cpp
// FUNCTION: 0x00874B90
void D3DDriver::D3DTextureCubeMap::CreateDeviceTexture(IDirect3DDevice9 *device, int, int)
{
    IDirect3DCubeTexture9 *tex;
    device->CreateCubeTexture(edgeLength, levels, usage, format, D3DPOOL_DEFAULT, &tex, 0);
    deviceTexture = tex;
}

// From
// src/Rendering/0x00874BD0_D3DDriver_D3DTextureCubeMap_D3DTextureCubeMap.cpp
// FUNCTION: 0x00874BD0
D3DDriver::D3DTextureCubeMap::D3DTextureCubeMap(IDirect3DCubeTexture9 *tex, unsigned edge, unsigned levels,
                                                unsigned usage, D3DFORMAT format, int bpp, int pool,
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
void D3DDriver::D3DTextureCubeMap::OnDeviceLost(IDirect3DDevice9 *)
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
                                      D3DFORMAT format, unsigned bytesPerPixel, int pool, D3DGraphicsDriver *driver)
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
    *size = sizeof(*this);
    int w = GetWidth();
    int h = GetHeight();
    D3DFORMAT fmt = format;
    if (fmt == D3DFMT_DXT1 || fmt == D3DFMT_DXT2 || fmt == D3DFMT_DXT3 || fmt == D3DFMT_DXT4 || fmt == D3DFMT_DXT5 ||
        fmt == MAKEFOURCC('A', 'T', 'I', '2'))
    {
        w /= 4;
        h /= 4;
    }
    int total = bytesPerPixel * h * w;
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
        *footprint = *footprint + (bytesPerPixel * h * w) / div;
        --n;
    }
}

// From
// src/Rendering/0x00874FE0_D3DDriver_D3DTextureCubeMap_GetMemoryFootprint.cpp
// FUNCTION: 0x00874FE0
void D3DDriver::D3DTextureCubeMap::GetMemoryFootprint(int *size, int *footprint)
{
    *footprint = 0;
    *size = sizeof(*this);
    int edge = edgeLength;
    if (format == D3DFMT_DXT1 || format == D3DFMT_DXT2 || format == D3DFMT_DXT3 || format == D3DFMT_DXT4 ||
        format == D3DFMT_DXT5 || format == MAKEFOURCC('A', 'T', 'I', '2'))
    {
        edge /= 4;
    }
    int total = bytesPerPixel * edge * edge * 6;
    *footprint = total;
    if (levels == 0)
    {
        *footprint = (total * 4) / 3;
        return;
    }
    int n = levels - 1;
    int div = 1;
    if (n != 0)
    {
        do
        {
            div *= 4;
            *footprint = *footprint + (bytesPerPixel * edge * edge * 6) / div;
        } while (--n != 0);
    }
}

// From
// src/Rendering/0x008750A0_D3DDriver_D3DTextureVolume_GetMemoryFootprint.cpp
// FUNCTION: 0x008750A0
void D3DDriver::D3DTextureVolume::GetMemoryFootprint(int *size, int *footprint)
{
    *footprint = 0;
    *size = sizeof(*this);
    int w = width;
    int h = height;
    int d = depth;
    *footprint = bytesPerPixel * d * h * w;
    if (levels == 0)
    {
        *footprint = (*footprint * 8) / 7;
        return;
    }
    int div = 1;
    for (int i = levels - 1; i != 0; --i)
    {
        div = div * 8;
        int last = (bytesPerPixel * d * h * w) / div;
        *footprint = *footprint + last;
    }
}

// From src/Rendering/0x00875140_D3DDriver_D3DTextureVolume_D3DTextureVolume.cpp
// FUNCTION: 0x00875140
D3DDriver::D3DTextureVolume::D3DTextureVolume(IDirect3DVolumeTexture9 *tex, unsigned width, unsigned height,
                                              unsigned depth, unsigned levels, D3DFORMAT format, unsigned elemSize,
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
    return d3dTexture ? true : false;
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
void D3DDriver::D3DTextureVolume::OnDeviceLost(IDirect3DDevice9 *)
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

namespace D3DDriver
{
// The initializer at 0x00AD3C40 clears both the tree size (+0x08) and the default texture (+0x18).
// The 12-byte key follows the tree at +0x0C.
typedef Map<ScratchTextureKey, IDirect3DTexture9 *> ScratchTextureMap;

// FUNCTION: 0x00AD3C40 D3DDriver::`dynamic initializer for 'g_scratchTextureCache''
// FUNCTION: 0x00AD8C30 D3DDriver::`dynamic atexit destructor for 'g_scratchTextureCache''
ScratchTextureMap g_scratchTextureCache; // 0x00C3A1A0

// FUNCTION: 0x00875340 std::_Tree<std::_Tmap_traits<D3DDriver::ScratchTextureKey,IDirect3DTexture9 *,std::less<D3DDriver::ScratchTextureKey>,std::allocator<std::pair<D3DDriver::ScratchTextureKey const ,IDirect3DTexture9 *> >,0> >::_Max
// FUNCTION: 0x00875360 std::_Tree<std::_Tmap_traits<D3DDriver::ScratchTextureKey,IDirect3DTexture9 *,std::less<D3DDriver::ScratchTextureKey>,std::allocator<std::pair<D3DDriver::ScratchTextureKey const ,IDirect3DTexture9 *> >,0> >::const_iterator::_Dec
// FUNCTION: 0x008753F0 [thunk]:D3DDriver::D3DTextureCubeMap::`vector deleting destructor'
// FUNCTION: 0x00875400 [thunk]:D3DDriver::D3DTextureCubeMap::`vector deleting destructor'
// FUNCTION: 0x00875410 [thunk]:D3DDriver::D3DTexture2D::`vector deleting destructor'
// FUNCTION: 0x00875420 [thunk]:D3DDriver::D3DTexture2D::`vector deleting destructor'
// FUNCTION: 0x00875430 [thunk]:D3DDriver::D3DTextureCubeMap::`vector deleting destructor'
// FUNCTION: 0x00875440 [thunk]:D3DDriver::D3DTextureVolume::`vector deleting destructor'
// FUNCTION: 0x00875450 [thunk]:D3DDriver::D3DTextureVolume::`vector deleting destructor'
// FUNCTION: 0x00875460 [thunk]:D3DDriver::D3DTexture2D::`vector deleting destructor'
// FUNCTION: 0x00875470 [thunk]:D3DDriver::D3DTextureVolume::`vector deleting destructor'
// FUNCTION: 0x00875480 D3DDriver::D3DTextureCubeMap::`scalar deleting destructor'
// FUNCTION: 0x008754A0 D3DDriver::D3DTexture2D::`scalar deleting destructor'
// FUNCTION: 0x008754C0 D3DDriver::D3DTextureVolume::`scalar deleting destructor'
// FUNCTION: 0x008754E0 std::_Tree<std::_Tmap_traits<D3DDriver::ScratchTextureKey,IDirect3DTexture9 *,std::less<D3DDriver::ScratchTextureKey>,std::allocator<std::pair<D3DDriver::ScratchTextureKey const ,IDirect3DTexture9 *> >,0> >::_Lbound
// FUNCTION: 0x00875520 std::_Tree<std::_Tmap_traits<D3DDriver::ScratchTextureKey,IDirect3DTexture9 *,std::less<D3DDriver::ScratchTextureKey>,std::allocator<std::pair<D3DDriver::ScratchTextureKey const ,IDirect3DTexture9 *> >,0> >::const_iterator::_Inc
// FUNCTION: 0x00875590 std::_Tree<std::_Tmap_traits<D3DDriver::ScratchTextureKey,IDirect3DTexture9 *,std::less<D3DDriver::ScratchTextureKey>,std::allocator<std::pair<D3DDriver::ScratchTextureKey const ,IDirect3DTexture9 *> >,0> >::_Lrotate
// FUNCTION: 0x008755E0 std::_Tree<std::_Tmap_traits<D3DDriver::ScratchTextureKey,IDirect3DTexture9 *,std::less<D3DDriver::ScratchTextureKey>,std::allocator<std::pair<D3DDriver::ScratchTextureKey const ,IDirect3DTexture9 *> >,0> >::_Rrotate
// FUNCTION: 0x00875640 std::_Tree<std::_Tmap_traits<D3DDriver::ScratchTextureKey,IDirect3DTexture9 *,std::less<D3DDriver::ScratchTextureKey>,std::allocator<std::pair<D3DDriver::ScratchTextureKey const ,IDirect3DTexture9 *> >,0> >::_Buynode
// FUNCTION: 0x00875690 std::_Tree<std::_Tmap_traits<D3DDriver::ScratchTextureKey,IDirect3DTexture9 *,std::less<D3DDriver::ScratchTextureKey>,std::allocator<std::pair<D3DDriver::ScratchTextureKey const ,IDirect3DTexture9 *> >,0> >::find

// FUNCTION: 0x00875700
void ClearScratchTextureCache()
{
    ScratchTextureMap::Iterator it = g_scratchTextureCache.Begin();
    while (it.valid)
    {
        g_scratchTextureCache.Value(it)->Release();
        g_scratchTextureCache.Next(it);
    }
    g_scratchTextureCache.entries.clear();
}

} // namespace D3DDriver

// FUNCTION: 0x008757E0 std::_Tree<std::_Tmap_traits<D3DDriver::ScratchTextureKey,IDirect3DTexture9 *,std::less<D3DDriver::ScratchTextureKey>,std::allocator<std::pair<D3DDriver::ScratchTextureKey const ,IDirect3DTexture9 *> >,0> >::_Insert
// FUNCTION: 0x008759E0 std::_Tree<std::_Tmap_traits<D3DDriver::ScratchTextureKey,IDirect3DTexture9 *,std::less<D3DDriver::ScratchTextureKey>,std::allocator<std::pair<D3DDriver::ScratchTextureKey const ,IDirect3DTexture9 *> >,0> >::erase
// FUNCTION: 0x00875CA0 std::_Tree<std::_Tmap_traits<D3DDriver::ScratchTextureKey,IDirect3DTexture9 *,std::less<D3DDriver::ScratchTextureKey>,std::allocator<std::pair<D3DDriver::ScratchTextureKey const ,IDirect3DTexture9 *> >,0> >::insert
// FUNCTION: 0x00875D90 std::_Tree<std::_Tmap_traits<D3DDriver::ScratchTextureKey,IDirect3DTexture9 *,std::less<D3DDriver::ScratchTextureKey>,std::allocator<std::pair<D3DDriver::ScratchTextureKey const ,IDirect3DTexture9 *> >,0> >::erase
// FUNCTION: 0x00875E60 std::_Tree<std::_Tmap_traits<D3DDriver::ScratchTextureKey,IDirect3DTexture9 *,std::less<D3DDriver::ScratchTextureKey>,std::allocator<std::pair<D3DDriver::ScratchTextureKey const ,IDirect3DTexture9 *> >,0> >::insert
// FUNCTION: 0x00876050 std::map<D3DDriver::ScratchTextureKey,IDirect3DTexture9 *>::operator[]

// From
// src/Rendering/0x008760E0_D3DDriver_D3DTexture2D_CollectResourceFootprint.cpp
// FUNCTION: 0x008760E0
void D3DDriver::D3DTexture2D::CollectResourceFootprint(Graphics::MemoryFootprintTally *tally)
{
    int size;
    int footprint;
    GetMemoryFootprint(&size, &footprint);
    tally->Add(deviceTexture, footprint);
}

// From
// src/Rendering/0x00876120_D3DDriver_D3DTextureCubeMap_CollectResourceFootprint.cpp
// FUNCTION: 0x00876120
void D3DDriver::D3DTextureCubeMap::CollectResourceFootprint(Graphics::MemoryFootprintTally *tally)
{
    int size;
    int footprint;
    GetMemoryFootprint(&size, &footprint);
    tally->Add(deviceTexture, footprint);
}

// From
// src/Rendering/0x00876160_D3DDriver_D3DTextureVolume_CollectResourceFootprint.cpp
// FUNCTION: 0x00876160
void D3DDriver::D3DTextureVolume::CollectResourceFootprint(Graphics::MemoryFootprintTally *tally)
{
    int size;
    int footprint;
    GetMemoryFootprint(&size, &footprint);
    tally->Add(d3dTexture, footprint);
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void D3DDriver::D3DTextureCubeMap::OnDeviceReset(IDirect3DDevice9 *)
{
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void D3DDriver::D3DTextureCubeMap::ReleaseForReset(IDirect3DDevice9 *)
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

namespace D3DDriver
{
// FUNCTION: 0x008761A0
IDirect3DTexture9 *GetScratchTexture(int width, int height, D3DFORMAT format, IDirect3DDevice9 *device)
{
    ScratchTextureMap::Tree &textures = g_scratchTextureCache.entries;
    ScratchTextureKey key;
    key.width = width;
    key.height = height;
    key.format = format;
    if (textures.find(key) != textures.end())
    {
        return textures[key];
    }
    IDirect3DTexture9 *tex;
    device->CreateTexture(width, height, 1, 0, format, D3DPOOL_SYSTEMMEM, &tex, 0);
    textures[key] = tex;
    return tex;
}

} // namespace D3DDriver

// From src/Rendering/0x00876250_D3DDriver_D3DTexture2D_LockLevel.cpp
// FUNCTION: 0x00876250
void D3DDriver::D3DTexture2D::LockLevel(int level, const void *rect, Graphics::LockedRect *out, unsigned mask)
{
    if (pool == D3DPOOL_DEFAULT)
    {
        unsigned w = width >> level;
        unsigned h = height >> level;
        if (w <= 0)
        {
            w = 1;
        }
        if (h <= 0)
        {
            h = 1;
        }
        IDirect3DDevice9 *dev = D3DGraphicsDriverManager::Get()->GetCurrentDriver()->GetDevice();
        IDirect3DTexture9 *scratch = GetScratchTexture(w, h, format, dev);
        scratch->LockRect(0, (D3DLOCKED_RECT *)out, 0, TextureLockFlags(mask));
        return;
    }
    deviceTexture->LockRect(level, (D3DLOCKED_RECT *)out, static_cast<const RECT *>(rect), TextureLockFlags(mask));
}

// From src/Rendering/0x00876350_D3DDriver_D3DTextureCubeMap_LockFace.cpp
// FUNCTION: 0x00876350
void D3DDriver::D3DTextureCubeMap::LockFace(unsigned face, unsigned level, const tagRECT *rect,
                                            Graphics::LockedRect *locked, unsigned mask)
{
    if (pool == D3DPOOL_DEFAULT)
    {
        unsigned size = static_cast<int>(edgeLength) >> level;
        if (size <= 0)
        {
            size = 1;
        }
        IDirect3DDevice9 *dev = D3DGraphicsDriverManager::Get()->GetCurrentDriver()->GetDevice();
        IDirect3DTexture9 *tex = GetScratchTexture(size, size, format, dev);
        tex->LockRect(0, (D3DLOCKED_RECT *)locked, 0, TextureLockFlags(mask));
        return;
    }
    deviceTexture->LockRect(static_cast<D3DCUBEMAP_FACES>(face), level, (D3DLOCKED_RECT *)locked, rect,
                            TextureLockFlags(mask));
}

// From src/Rendering/0x00876450_D3DDriver_D3DTexture2D_UnlockLevel.cpp
// FUNCTION: 0x00876450
void D3DDriver::D3DTexture2D::UnlockLevel(int level)
{
    if (pool == D3DPOOL_DEFAULT)
    {
        unsigned w = width >> level;
        unsigned h = height >> level;
        if (w <= 0)
        {
            w = 1;
        }
        if (h <= 0)
        {
            h = 1;
        }
        IDirect3DDevice9 *dev = D3DGraphicsDriverManager::Get()->GetCurrentDriver()->GetDevice();
        IDirect3DTexture9 *scratch = GetScratchTexture(w, h, format, dev);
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
    if (pool == D3DPOOL_DEFAULT)
    {
        unsigned size = static_cast<int>(edgeLength) >> level;
        if (size <= 0)
        {
            size = 1;
        }
        IDirect3DDevice9 *dev = D3DGraphicsDriverManager::Get()->GetCurrentDriver()->GetDevice();
        IDirect3DTexture9 *scratch = GetScratchTexture(size, size, format, dev);
        scratch->UnlockRect(0);
        IDirect3DSurface9 *scratchSurf;
        scratch->GetSurfaceLevel(0, &scratchSurf);
        IDirect3DSurface9 *cubeSurf;
        deviceTexture->GetCubeMapSurface(static_cast<D3DCUBEMAP_FACES>(face), level, &cubeSurf);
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
        deviceTexture->UnlockRect(static_cast<D3DCUBEMAP_FACES>(face), level);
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
void D3DDriver::D3DTextureVolume::ReleaseForReset(IDirect3DDevice9 *)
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
