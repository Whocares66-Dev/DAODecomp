#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "D3DDriver/D3DTextureCubeMap.h"
#include "D3DDriver/D3DStateCache.h"
#include "Graphics/MemoryFootprintTally.h"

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

namespace D3DDriver
{
void *GetScratchTexture(int w, int h, unsigned format, unsigned usage);
}

__forceinline unsigned CubeFaceFlags(unsigned a)
{
    return ((a & 1) ? 0x2000 : 0) | ((a & 2) ? 0x0010 : 0) | ((a & 4) ? 0x4000 : 0) | ((a & 8) ? 0x8000 : 0) |
           ((a & 0x10) ? 0x1000 : 0) | ((a & 0x20) ? 0x0800 : 0);
}

namespace D3DDriver
{
void *GetScratchTexture(int w, int h, unsigned format, void *device);
}

// FUNCTION: 0x00874A60
void D3DDriver::D3DTextureCubeMap::BindToStageIfValid(int stage)
{
    if (stage >= 0)
    {
        stateCache->SetTexture(stage, GetBaseTexture(), false);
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
// src/Rendering/0x00876120_D3DDriver_D3DTextureCubeMap_CollectResourceFootprint.cpp
// FUNCTION: 0x00876120
void D3DDriver::D3DTextureCubeMap::CollectResourceFootprint(Graphics::MemoryFootprintTally *tally)
{
    int a;
    int b;
    GetMemoryFootprint(&a, &b);
    tally->Add(reinterpret_cast<unsigned int>(deviceTexture), b);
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
        void *mgr = D3DGraphicsDriverManager::Get();
        void *drv = ((ManagerVfn)(*(void ***)mgr)[7])(mgr);
        unsigned v = (unsigned)((ManagerVfn)(*(void ***)drv)[62])(drv);
        void *tex = GetScratchTexture(size, size, format, v);
        unsigned f = CubeFaceFlags(a5);
        ((LockFace5Fn)(*(void ***)tex)[19])(tex, 0, a4, 0, f);
        return;
    }
    unsigned f = CubeFaceFlags(a5);
    ((LockFace6Fn)(*(void ***)deviceTexture)[19])(deviceTexture, a1, a2, a4, a3, f);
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
        void *drv = ((void *(__thiscall *)(void *))(*(void ***)mgr)[7])(mgr);
        void *dev = ((void *(__thiscall *)(void *))(*(void ***)drv)[62])(drv);
        void *scratch = GetScratchTexture(size, size, format, dev);
        ((void(__stdcall *)(void *, int))(*(void ***)scratch)[20])(scratch, 0);
        void *scratchSurf;
        ((int(__stdcall *)(void *, unsigned, void **))(*(void ***)scratch)[18])(scratch, 0, &scratchSurf);
        void *cubeSurf;
        ((int(__stdcall *)(void *, int, unsigned, void **))(*(void ***)deviceTexture)[18])(deviceTexture, face, level,
                                                                                           &cubeSurf);
        int srcRect[4];
        srcRect[0] = 0;
        srcRect[1] = 0;
        int destPoint[2];
        destPoint[0] = 0;
        destPoint[1] = 0;
        srcRect[2] = size;
        srcRect[3] = size;
        ((int(__stdcall *)(void *, void *, int *, void *, int *))(*(void ***)dev)[30])(dev, scratchSurf, srcRect,
                                                                                       cubeSurf, destPoint);
        ((int(__stdcall *)(void *))(*(void ***)scratchSurf)[2])(scratchSurf);
        ((int(__stdcall *)(void *))(*(void ***)cubeSurf)[2])(cubeSurf);
    }
    else
    {
        ((void(__stdcall *)(void *, int, unsigned))(*(void ***)deviceTexture)[20])(deviceTexture, face, level);
    }
}

// FUNCTION: 0x00424060
int D3DDriver::D3DTextureCubeMap::GetBytesPerPixel()
{
    return bytesPerPixel;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void D3DDriver::D3DTextureCubeMap::OnDeviceReset(IDirect3DDevice9 *)
{}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void D3DDriver::D3DTextureCubeMap::ReleaseForReset(int)
{}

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
