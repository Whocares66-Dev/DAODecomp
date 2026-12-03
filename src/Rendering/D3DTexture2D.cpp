// The original translation unit of the object 0x008749D0..0x00874A60 (tools/tu_map.py), functions in exe order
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

// FUNCTION: 0x0081F0F0
int D3DDriver::D3DTexture2D::GetHeight()
{
    return height;
}

// FUNCTION: 0x00874E40
int D3DDriver::D3DTexture2D::GetPool()
{
    return pool;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void D3DDriver::D3DTexture2D::OnDeviceReset(IDirect3DDevice9 *)
{}
