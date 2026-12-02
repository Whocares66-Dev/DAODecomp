#include <d3d9.h>
#include <map>
#include "D3DDriver/D3DBatch.h"
#include "D3DDriver/ScratchTextureKey.h" // verified class header (tools/adopt.py)
#include <math.h>

// From src/Rendering/0x00865230_D3DDriver_GetFormatColorBits.cpp
namespace D3DDriver
{
int GetFormatColorBits(int format);
}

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
}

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
struct Adapter
{
    int field0;         // +0x00
    int field4;         // +0x04
    char pad8[0xbc];    // +0x08
    unsigned vsVersion; // +0xc4
    char padc8[4];      // +0xc8
    unsigned psVersion; // +0xcc
    char padd0[0x48];   // +0xd0
    int field118;       // +0x118
};
struct Interface
{
    void **vtbl;
};
bool __stdcall IsShaderModel2Capable(Interface *d3d, Adapter *a2, int a3, int a4, int a5);
} // namespace D3DDriver

typedef int(__stdcall *CheckDeviceFormatFn)(void *self, int a, int b, int c, unsigned d, int e, int f);

// FUNCTION: 0x008655B0
bool __stdcall D3DDriver::IsShaderModel2Capable(Interface *d3d, Adapter *a2, int a3, int a4, int a5)
{
    if (a2->vsVersion < D3DVS_VERSION(2, 0))
        return false;
    if (a2->psVersion < D3DPS_VERSION(2, 0))
        return false;
    if (a2->field118 < 0x80)
        return false;
    ((CheckDeviceFormatFn)d3d->vtbl[10])(d3d, a2->field4, a2->field0, a3, D3DUSAGE_QUERY_POSTPIXELSHADER_BLENDING,
                                         D3DRTYPE_TEXTURE, a4);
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

// FUNCTION: 0x008699E0
unsigned int D3DDriver::GetVertexElementTypeSize(int type)
{
    return s_vertexElementTypeSizes[type];
}

// From src/Rendering/0x0086E020_D3DDriver_NvapiStatusIsError.cpp
// Candidate for 0x0086E020 D3DDriver::NvapiStatusIsError.

void FUN_00A1E7A4(int status, char *buf);

namespace D3DDriver
{
bool NvapiStatusIsError(int status);
}

namespace D3DDriver
{
unsigned int VertexElementSizeOf(int type);
} // namespace D3DDriver

// FUNCTION: 0x00869F20
unsigned int D3DDriver::VertexElementSizeOf(int type)
{
    return GetVertexElementTypeSize(type);
}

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

// From src/Rendering/0x00875700_D3DDriver_ClearScratchTextureCache.cpp
// Candidate for 0x00875700 D3DDriver::ClearScratchTextureCache.

namespace D3DDriver
{
typedef std::map<ScratchTextureKey, IDirect3DTexture9 *> ScratchMap;
extern ScratchMap g_scratchTextureCache;
void ClearScratchTextureCache();
} // namespace D3DDriver

template <class It> struct ForEachState
{
    It it;
    bool more;
};

// FUNCTION: 0x00875700
void __cdecl D3DDriver::ClearScratchTextureCache(void)
{
    static IDirect3DTexture9 *s_defaultValue;
    ForEachState<ScratchMap::const_iterator> s;
    if (!g_scratchTextureCache.empty())
    {
        s.it = g_scratchTextureCache.begin();
        s.more = true;
        for (;;)
        {
            IDirect3DTexture9 *const &tex = s.more ? s.it->second : s_defaultValue;
            bool cur = s.more;
            tex->Release();
            if (!cur)
                break;
            ++s.it;
            if (s.it == g_scratchTextureCache.end() || !s.more)
                break;
        }
    }
    g_scratchTextureCache.clear();
}

// From src/Rendering/0x008761A0_D3DDriver_GetScratchTexture.cpp
namespace D3DDriver
{
typedef std::map<ScratchTextureKey, IDirect3DTexture9 *> ScratchTextureMap;
extern ScratchTextureMap g_scratchTextureCache; // 0x00C3A1A0
IDirect3DTexture9 *GetScratchTexture(int width, int height, int format, IDirect3DDevice9 *device);
} // namespace D3DDriver

// Out of line in the exe: find 0x00875690, operator[] 0x00876050.
template __declspec(noinline)
D3DDriver::ScratchTextureMap::iterator D3DDriver::ScratchTextureMap::_Mybase::find(
    const D3DDriver::ScratchTextureKey &key);
template __declspec(noinline) IDirect3DTexture9 *&D3DDriver::ScratchTextureMap::operator[](const D3DDriver::ScratchTextureKey &key);

// FUNCTION: 0x008761A0
IDirect3DTexture9 *D3DDriver::GetScratchTexture(int width, int height, int format, IDirect3DDevice9 *device)
{
    ScratchTextureKey key;
    key.width = width;
    key.height = height;
    key.format = format;
    if (g_scratchTextureCache.find(key) != g_scratchTextureCache.end())
    {
        return g_scratchTextureCache[key];
    }
    IDirect3DTexture9 *tex;
    device->CreateTexture(width, height, 1, 0, (D3DFORMAT)format, D3DPOOL_SYSTEMMEM, &tex, 0);
    g_scratchTextureCache[key] = tex;
    return tex;
}

// From src/Rendering/0x00876680_D3DDriver_ToD3DXImageFileFormat.cpp
// Candidate for 0x00876680 D3DDriver::ToD3DXImageFileFormat.

namespace D3DDriver
{
unsigned ToD3DXImageFileFormat(unsigned format);
}

// FUNCTION: 0x00876680
unsigned D3DDriver::ToD3DXImageFileFormat(unsigned format)
{
    switch (format)
    {
    case 0:
        return 0;
    case 1:
        return 2;
    case 2:
        return 4;
    case 3:
        return 3;
    case 4:
        return 1;
    default:
        return 0;
    }
}

// From src/Rendering/0x00879430_D3DDriver_NextPowerOfTwo.cpp
// Candidate for 0x00879430 D3DDriver::NextPowerOfTwo.

namespace D3DDriver
{
int NextPowerOfTwo(int n);
}

// FUNCTION: 0x00879430
int D3DDriver::NextPowerOfTwo(int n)
{
    float a = (float)log((double)n);
    a = a / (float)log(2.0);
    float c = (float)ceil((double)a);
    float r = (float)pow(2.0, (double)c);
    return (int)r;
}
