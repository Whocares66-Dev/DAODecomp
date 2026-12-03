// The original translation unit of the object 0x008760E0..0x008761A0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "D3DDriver/D3DTexture2D.h"
#include "D3DDriver/D3DStateCache.h"
#include "Graphics/MemoryFootprintTally.h" // verified class header (tools/adopt.py)
#include "D3DDriver/D3DGraphicsDriverManager.h"

namespace D3DDriver
{
inline D3DTextureMixIn::~D3DTextureMixIn()
{
}

void *GetScratchTexture(int width, int height, unsigned format, unsigned pool);

void *GetScratchTexture(int w, int h, unsigned format, IDirect3DDevice9 *device);

} // namespace D3DDriver

#include "D3DDriver/D3DTextureCubeMap.h"

typedef int(__stdcall *CreateCubeTextureFn)(IDirect3DDevice9 *self, unsigned edgeLength, unsigned levels,
                                            unsigned usage, unsigned format, unsigned pool,
                                            IDirect3DCubeTexture9 **ppCubeTexture, void **pSharedHandle);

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

#include "D3DDriver/D3DTextureVolume.h"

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
