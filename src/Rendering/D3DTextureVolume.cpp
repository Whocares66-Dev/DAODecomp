#include "D3DDriver/D3DTextureVolume.h"
#include "D3DDriver/D3DStateCache.h"
#include "Graphics/MemoryFootprintTally.h"

namespace D3DDriver
{
inline D3DTextureMixIn::~D3DTextureMixIn()
{
}
} // namespace D3DDriver

// The same code as D3DTextureCubeMap's (0x00874A00, 0x00874A60): the linker
// kept one copy for both tables.
void D3DDriver::D3DTextureVolume::BindToStage(int stage)
{
    stateCache->SetTexture(stage, GetBaseTexture(), false);
}

void D3DDriver::D3DTextureVolume::BindToStageIfValid(int stage)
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

// FUNCTION: 0x00875220
int D3DDriver::D3DTextureVolume::GetBytesPerPixel()
{
    return bytesPerPixel;
}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void D3DDriver::D3DTextureVolume::OnDeviceReset(IDirect3DDevice9 *)
{}

// the exe folds this trivial body with Stub::NoOp_4 (0x00455850)
void D3DDriver::D3DTextureVolume::ReleaseForReset(int)
{}

// folded in the exe with Stub::GetDword_0x3C (0x004F6A90)
int D3DDriver::D3DTextureVolume::GetWidth()
{
    return width;
}
