// The original translation unit of the object 0x008760E0..0x008761A0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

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

#include "D3DDriver/D3DTextureVolume.h"

// FUNCTION: 0x00424060
int D3DDriver::D3DTextureCubeMap::GetBytesPerPixel()
{
    return bytesPerPixel;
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
