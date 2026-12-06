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

// From src/Rendering/0x008655B0_D3DDriver_IsShaderModel2Capable.cpp

namespace D3DDriver
{
bool __stdcall IsShaderModel2Capable(IDirect3D9 *d3d, D3DCAPS9 *caps, D3DFORMAT adapterFormat,
                                     D3DFORMAT backBufferFormat, bool windowed);

} // namespace D3DDriver
// FUNCTION: 0x008655B0
bool __stdcall D3DDriver::IsShaderModel2Capable(IDirect3D9 *d3d, D3DCAPS9 *caps, D3DFORMAT adapterFormat,
                                                D3DFORMAT backBufferFormat, bool windowed)
{
    if (caps->VertexShaderVersion < D3DVS_VERSION(2, 0))
        return false;
    if (caps->PixelShaderVersion < D3DPS_VERSION(2, 0))
        return false;
    if (caps->PS20Caps.NumInstructionSlots < 0x80)
        return false;
    d3d->CheckDeviceFormat(caps->AdapterOrdinal, caps->DeviceType, adapterFormat,
                           D3DUSAGE_QUERY_POSTPIXELSHADER_BLENDING, D3DRTYPE_TEXTURE, backBufferFormat);
    return true;
}

// From src/Rendering/0x00865610_D3DDriver_ChooseBehaviorFlags.cpp

namespace D3DDriver
{
class BehaviorOut
{
  public:
    char pad0[0xc];
    unsigned flags; // +0x0c
};

class DeviceCaps
{
  public:
    char pad0[0x1c];
    unsigned caps; // +0x1c
    char pad1[0xa4];
    unsigned swVertexCap; // +0xc4
};

void __stdcall ChooseBehaviorFlags(BehaviorOut *out, DeviceCaps *src);

} // namespace D3DDriver
// FUNCTION: 0x00865610
void __stdcall D3DDriver::ChooseBehaviorFlags(BehaviorOut *out, DeviceCaps *src)
{
    if ((src->caps & D3DDEVCAPS_HWTRANSFORMANDLIGHT) == 0 || src->swVertexCap < D3DVS_VERSION(1, 1))
        out->flags = D3DCREATE_SOFTWARE_VERTEXPROCESSING;
    else
        out->flags = D3DCREATE_HARDWARE_VERTEXPROCESSING;
    if ((src->caps & D3DDEVCAPS_PUREDEVICE) != 0 && (out->flags & D3DCREATE_SOFTWARE_VERTEXPROCESSING) != 0)
        out->flags |= D3DCREATE_PUREDEVICE;
}

// From src/Rendering/0x008699E0_D3DDriver_GetVertexElementTypeSize.cpp
// Candidate for 0x008699E0 D3DDriver::GetVertexElementTypeSize. Check: python
// tools/daocheck.py <this file> Put the declarations it needs above (classes,
// callees, globals), then the function.

namespace D3DDriver
{
int s_vertexElementTypeSizes[17] = {4, 8, 12, 16, 4, 4, 4, 8, 4, 4, 8, 4, 8, 4, 4, 4, 8};

unsigned int GetVertexElementTypeSize(int type);

} // namespace D3DDriver
// From src/Rendering/0x0086E020_D3DDriver_NvapiStatusIsError.cpp
// Candidate for 0x0086E020 D3DDriver::NvapiStatusIsError.

int FUN_00A1E7A4(int status, char *buf);

namespace D3DDriver
{
bool NvapiStatusIsError(int status);

unsigned int VertexElementSizeOf(int type);

} // namespace D3DDriver
// FUNCTION: 0x0086E020
bool D3DDriver::NvapiStatusIsError(int status)
{
    char buf[0x40];
    if (status == 0)
    {
        return false;
    }
    FUN_00A1E7A4(status, buf);
    return true;
}

// From src/Rendering/0x00879430_D3DDriver_NextPowerOfTwo.cpp
// Candidate for 0x00879430 D3DDriver::NextPowerOfTwo.

namespace D3DDriver
{
int NextPowerOfTwo(int n);

} // namespace D3DDriver
// FUNCTION: 0x00879430
int D3DDriver::NextPowerOfTwo(int n)
{
    float a = (float)log((double)n);
    a = a / (float)log(2.0);
    float c = (float)ceil((double)a);
    float r = (float)pow(2.0, (double)c);
    return (int)r;
}
