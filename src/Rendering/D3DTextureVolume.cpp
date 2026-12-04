// The original translation unit of the object 0x00874A60..0x00875700 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "D3DDriver/D3DTextureCubeMap.h"
#include "D3DDriver/D3DStateCache.h"
#include "Graphics/MemoryFootprintTally.h"
#include "D3DDriver/D3DTextureVolume.h"
#include "D3DDriver/D3DTexture2D.h"
#include "M2DA.h"
#include "Gff4/StructReader.h"
#include "D3DDriver/ScratchTextureKey.h"

typedef int(__stdcall *CreateCubeTextureFn)(IDirect3DDevice9 *self, unsigned edgeLength, unsigned levels,
                                            unsigned usage, unsigned format, unsigned pool,
                                            IDirect3DCubeTexture9 **ppCubeTexture, void **pSharedHandle);

namespace D3DDriver
{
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
        int(__stdcall * fn)(IDirect3DDevice9 *, int, int, unsigned, unsigned, unsigned, unsigned, IDirect3DTexture9 **,
                            void **);
        fn = (int(__stdcall *)(IDirect3DDevice9 *, int, int, unsigned, unsigned, unsigned, unsigned,
                               IDirect3DTexture9 **, void **))(*(void ***)device)[23];
        fn(device, w, h, levels, usage, format, 0, (IDirect3DTexture9 **)&w, 0);
        deviceTexture = (IDirect3DTexture9 *)w;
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

static __forceinline Gff4::StructReader EmptyRow()
{
    Gff4::StructReader row;
    row.image = 0;
    row.imageSize = 0;
    row.dataPtr = 0;
    return row;
}

struct CursorPeek : std::list<ECBase::ECString>::iterator
{
    void *Node() const volatile
    {
        return _Ptr;
    }
};

struct ListPeek : std::list<ECBase::ECString>
{
    static ECBase::ECString &ValueOf(void *node)
    {
        return ((_Nodeptr)node)->_Myval;
    }
    static void *Head(const std::list<ECBase::ECString> *list)
    {
        return ((const ListPeek *)list)->_Myhead;
    }
};

// ECList's cursor read inline: the element at a valid position (checked against
// the head), else the fallback at +0xC.
static __forceinline ECBase::ECString &CursorElement(ECBase::ECList<ECBase::ECString> *list,
                                                     const ECBase::ECList<ECBase::ECString>::Cursor &pos)
{
    if (pos.second)
    {
        const volatile CursorPeek &iter = *(const volatile CursorPeek *)&pos.first;
        const std::list<ECBase::ECString> *container = (const std::list<ECBase::ECString> *)iter._Mycont;
        if (!container)
            _invalid_parameter_noinfo();
        void *node = iter.Node();
        if (node == ListPeek::Head(container))
            _invalid_parameter_noinfo();
        return ListPeek::ValueOf(node);
    }
    return list->defaultValue;
}

// FUNCTION: 0x00875210
unsigned int M2DA::GetColumnCount()
{
    return columnCount;
}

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
int ScratchTextureKey::operator<(const ScratchTextureKey &o) const
{
    return width < o.width || (width == o.width && height < o.height) ||
           (width == o.width && height == o.height && format < o.format);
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

// folded in the exe with 0x00424040
int D3DDriver::D3DTextureVolume::GetDepth()
{
    return depth;
}

// folded in the exe with 0x004F6A80
IDirect3DBaseTexture9 *D3DDriver::D3DTextureVolume::GetBaseTexture()
{
    return d3dTexture;
}
