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
