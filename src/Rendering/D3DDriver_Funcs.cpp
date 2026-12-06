#include "PCH/GraphicsPCH.h"
#include <d3d9.h>
#include <map>
#include "D3DDriver/D3DBatch.h"
#include "D3DDriver/ScratchTextureKey.h"
#include "D3DDriver/D3DTexture2D.h"
#include "D3DDriver/D3DStateCache.h"
#include "Graphics/MemoryFootprintTally.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "D3DDriver/D3DTextureCubeMap.h"
#include "D3DDriver/D3DTextureVolume.h"
#include "Graphics/RenderTarget.h"
#include <math.h>

// From src/Rendering/0x00865230_D3DDriver_GetFormatColorBits.cpp

namespace D3DDriver
{
int GetFormatColorBits(int format);

} // namespace D3DDriver
// FUNCTION: 0x00865230
int D3DDriver::GetFormatColorBits(int format)
{
    switch (format)
    {
    case D3DFMT_R8G8B8:
        return 8;
    case D3DFMT_A8R8G8B8:
        return 8;
    case D3DFMT_X8R8G8B8:
        return 8;
    case D3DFMT_R5G6B5:
        return 5;
    case D3DFMT_X1R5G5B5:
        return 5;
    case D3DFMT_A1R5G5B5:
        return 5;
    case D3DFMT_A4R4G4B4:
        return 4;
    case D3DFMT_R3G3B2:
        return 2;
    case D3DFMT_A8:
        return 0;
    case D3DFMT_A8R3G3B2:
        return 2;
    case D3DFMT_X4R4G4B4:
        return 4;
    case D3DFMT_A2B10G10R10:
        return 10;
    case D3DFMT_A8B8G8R8:
        return 8;
    case D3DFMT_X8B8G8R8:
        return 0;
    case D3DFMT_G16R16:
        return 0;
    case D3DFMT_A2R10G10B10:
        return 10;
    case D3DFMT_A16B16G16R16:
        return 0x10;
    default:
        return 0;
    }
}

// From src/Rendering/0x008652B0_D3DDriver_GetFormatDepthBits.cpp
// Candidate for 0x008652B0 D3DDriver::GetFormatDepthBits.

namespace D3DDriver
{
unsigned GetPrimitiveCount(unsigned count, unsigned primitiveType);

int GetFormatDepthBits(int format);

} // namespace D3DDriver
// FUNCTION: 0x008652B0
int D3DDriver::GetFormatDepthBits(int format)
{
    switch (format)
    {
    case D3DFMT_D32:
    case D3DFMT_D32F_LOCKABLE:
        return 0x20;
    case D3DFMT_D24S8:
    case D3DFMT_D24X8:
    case D3DFMT_D24X4S4:
    case D3DFMT_D24FS8:
        return 0x18;
    case D3DFMT_D16_LOCKABLE:
    case D3DFMT_D16:
        return 0x10;
    case D3DFMT_D15S1:
        return 0xf;
    default:
        return 0;
    }
}

// From src/Rendering/0x00865310_D3DDriver_GetFormatStencilBits.cpp

namespace D3DDriver
{
unsigned GetFormatStencilBits(unsigned format);

} // namespace D3DDriver
// FUNCTION: 0x00865310
unsigned D3DDriver::GetFormatStencilBits(unsigned format)
{
    switch (format)
    {
    case D3DFMT_D16_LOCKABLE:
    case D3DFMT_D32:
    case D3DFMT_D24X8:
    case D3DFMT_D16:
    case D3DFMT_D32F_LOCKABLE:
        return 0;
    case D3DFMT_D15S1:
        return 1;
    case D3DFMT_D24X4S4:
        return 4;
    case D3DFMT_D24S8:
    case D3DFMT_D24FS8:
        return 8;
    case 72:
    case 74:
    case 76:
    case 78:
    case 81:
    default:
        return 0;
    }
}
