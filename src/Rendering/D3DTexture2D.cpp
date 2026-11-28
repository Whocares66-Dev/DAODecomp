#include "D3DDriver/D3DTexture2D.h"
#include "D3DDriver/D3DStateCache.h"
#include "Graphics/MemoryFootprintTally.h" // verified class header (tools/adopt.py)
#include "D3DDriver/D3DGraphicsDriverManager.h"

namespace D3DDriver
{
inline D3DTextureMixIn::~D3DTextureMixIn()
{
}
} // namespace D3DDriver

namespace D3DDriver
{
void *GetScratchTexture(int width, int height, unsigned format, unsigned pool);
}

namespace D3DDriver
{
void *GetScratchTexture(int w, int h, unsigned format, IDirect3DDevice9 *device);
}

// From src/Rendering/0x008749D0_D3DDriver_D3DTexture2D_BindToStage.cpp
// FUNCTION: 0x008749D0
void D3DDriver::D3DTexture2D::BindToStage(int stage)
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
// src/Rendering/0x008760E0_D3DDriver_D3DTexture2D_CollectResourceFootprint.cpp
// FUNCTION: 0x008760E0
void D3DDriver::D3DTexture2D::CollectResourceFootprint(Graphics::MemoryFootprintTally *tally)
{
    int bytes;
    int unused;
    GetMemoryFootprint(&unused, &bytes);
    tally->Add(reinterpret_cast<unsigned int>(deviceTexture), bytes);
}

// From src/Rendering/0x00876250_D3DDriver_D3DTexture2D_LockLevel.cpp
// FUNCTION: 0x00876250
void D3DDriver::D3DTexture2D::LockLevel(int level, int *rect, Graphics::LockedRect *out, unsigned mask)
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
        void *m = D3DGraphicsDriverManager::Get();
        typedef void *(__thiscall * VFn)(void *);
        void *dev = ((VFn)(*(void ***)m)[7])(m);
        unsigned fmt2 = (unsigned)(size_t)((VFn)(*(void ***)dev)[62])(dev);
        void *scratch = GetScratchTexture(w, h, format, fmt2);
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
        typedef long(__stdcall * LockFn)(void *, unsigned, void *, void *, unsigned);
        ((LockFn)(*(void ***)scratch)[19])(scratch, 0, out, 0, flags);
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
    typedef long(__stdcall * LockFn2)(void *, int, void *, void *, unsigned);
    ((LockFn2)(*(void ***)deviceTexture)[19])(deviceTexture, level, out, rect, flags);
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
        void *a = ((void *(__thiscall *)(void *))(*(void ***)mgr)[7])(mgr);
        IDirect3DDevice9 *dev = (IDirect3DDevice9 *)((void *(__thiscall *)(void *))(*(void ***)a)[62])(a);
        IDirect3DTexture9 *scratch = (IDirect3DTexture9 *)GetScratchTexture(w, h, format, dev);
        ((void(__stdcall *)(IDirect3DTexture9 *, unsigned))(*(void ***)scratch)[20])(scratch, 0);
        void *scratchSurf;
        ((void(__stdcall *)(IDirect3DTexture9 *, unsigned, void **))(*(void ***)scratch)[18])(scratch, 0, &scratchSurf);
        void *levelSurf;
        ((void(__stdcall *)(IDirect3DTexture9 *, int, void **))(*(void ***)deviceTexture)[18])(deviceTexture, level,
                                                                                               &levelSurf);
        ((void(__stdcall *)(IDirect3DDevice9 *, void *, void *, void *, void *))(*(void ***)dev)[30])(dev, scratchSurf,
                                                                                                      0, levelSurf, 0);
        ((unsigned(__stdcall *)(void *))(*(void ***)scratchSurf)[2])(scratchSurf);
        ((unsigned(__stdcall *)(void *))(*(void ***)levelSurf)[2])(levelSurf);
    }
    else
    {
        ((void(__stdcall *)(IDirect3DTexture9 *, unsigned))(*(void ***)deviceTexture)[20])(deviceTexture, level);
    }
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
