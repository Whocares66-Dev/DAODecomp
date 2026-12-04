#include "dao_vc8_intrin.h"
#include <intrin.h>
#include "Graphics/MaterialStateEntry.h"
#include <windows.h>
#include "ECBase/ECString.h"
#include <vector>
#include "Math/Matrix4x4f.h"
#include "Math/Float4.h"
#include "Renderer/RenderContext.h"
#include "Renderer/FBFloat32Resource.h"
#include "Graphics.h"
#include "Graphics/IAnimatable.h"
#include "Graphics/IRenderable.h"
#include "Graphics/IRenderableNode.h"
#include "Graphics/ISceneInstance.h"
#include "Renderer/LightState.h"
#include "Graphics/MaterialParam.h"
#include "GraphicsStructures/ObjectNodeMesh.h"
#include "Renderer/FBRenderTargetResource.h"
#include "Renderer/ShadowMaps/Partition.h"

#include "Renderer/FrameBufferEffects.h"
#include "GraphicsStructures/Object.h"
#include "ECBase/ECDynArray.h"

extern "C" int __cdecl _wcsicmp(const wchar_t *, const wchar_t *);

extern "C" void *__cdecl memcpy(void *dst, const void *src, size_t count);

extern "C" wchar_t *__cdecl wcstok(wchar_t *string, const wchar_t *delimiters);

void __cdecl _invalid_parameter_noinfo();

extern float g_sceneFocalPlane;

struct ColorValue
{
    float x, y, z, w;
};

namespace Renderer
{
namespace ShadowMaps
{
void *__cdecl GetCurrentPartition();
}
} // namespace Renderer

namespace Renderer
{
namespace ShadowMaps
{
struct ShaderBuffer;
extern ShaderBuffer s_shaderBuffer;
} // namespace ShadowMaps
} // namespace Renderer

namespace GraphicsStructures
{
class SpeedTreeInstance;
}

namespace SpeedTree
{
void __cdecl GetInstanceLeafAngles(GraphicsStructures::SpeedTreeInstance *instance, void **outData,
                                   unsigned int *outSize);
}

namespace SpeedTree
{
void __cdecl GetInstanceWindMatrices(void *instance, void **outData, unsigned int *outSize);
}

extern unsigned char g_depthPassColorWrite;

namespace Renderer
{
namespace ShadowMaps
{
void *__cdecl GetNearPartition();
}
} // namespace Renderer

namespace Renderer
{
namespace ShadowMaps
{
void *__cdecl GetFarPartition();
}
} // namespace Renderer

namespace Renderer
{
void *__cdecl GetPreallocatedResource(int index);
}

namespace Renderer
{
void *__cdecl GetColorCurveTextureRef();
}

namespace std
{
template __declspec(noinline) void vector<Math::Float4>::resize(size_type count);
} // namespace std

__forceinline float *ConstAt0(std::vector<Math::Float4> &v)
{
    ECBase::ECDynArray<Math::Float4> &a = static_cast<ECBase::ECDynArray<Math::Float4> &>(v);
    if (a.RawFirst() == 0 || a.RawLast() - a.RawFirst() == 0)
        return (float *)&ECBase::ECDynArray<Math::VectorUA4f>::s_default;
    if (!((unsigned int)(a.RawLast() - a.RawFirst()) > 0u))
        _invalid_parameter_noinfo();
    return (float *)a.RawFirst();
}

__forceinline float *ConstAt1(std::vector<Math::Float4> &v)
{
    ECBase::ECDynArray<Math::Float4> &a = static_cast<ECBase::ECDynArray<Math::Float4> &>(v);
    unsigned n = a.RawFirst() == 0 ? 0 : a.RawLast() - a.RawFirst();
    return n > 1 ? (float *)(a.RawFirst() + 1) : (float *)&ECBase::ECDynArray<Math::VectorUA4f>::s_default;
}

__forceinline Math::Float4 *Data(std::vector<Math::Float4> &v)
{
    ECBase::ECDynArray<Math::Float4> &a = static_cast<ECBase::ECDynArray<Math::Float4> &>(v);
    unsigned n = a.RawFirst() == 0 ? 0 : a.RawLast() - a.RawFirst();
    if (n)
    {
        Math::Float4 *ptr = a.RawFirst();
        if (ptr > a.RawLast())
            _invalid_parameter_noinfo();
        if (ptr >= a.RawLast())
            _invalid_parameter_noinfo();
        return ptr;
    }
    else
    {
        return 0;
    }
}

bool g_forceSimplePixelShader;

bool g_materialGlobalFlag;

namespace Multithreading
{
unsigned int GetCurrentThreadId();
}

extern unsigned int g_graphicsThreadId;

bool g_multiProcessorMode;

__m128 g_fogOverrideColor;

float g_fogOverrideIntensity;

float g_fogOverrideCap;

float g_fogOverrideZenith;

__forceinline wchar_t ResourceNameCharAt(const ECBase::ECString &name, unsigned i)
{
    if (i <= name.GetLength())
        return name.textref()[i];
    return 0;
}

struct __declspec(align(16)) MatrixStorage
{
    Math::Float4 row0, row1, row2, row3;
};

// Out of line in the exe for this element (0x004F8DC0), defined after
// ProvideVector4Parameter, its caller.
template <> void *ECBase::ECDynArray<Graphics::IAnimatableNode *>::At(unsigned int n);

// Device state ids returned by Graphics::ParseDeviceStateName.
enum DeviceStateId
{
    DS_ZENABLE = 0,
    DS_FILLMODE = 1,
    DS_SHADEMODE = 2,
    DS_ZWRITEENABLE = 3,
    DS_ALPHATESTENABLE = 4,
    DS_SRCBLEND = 5,
    DS_DESTBLEND = 6,
    DS_CULLMODE = 7,
    DS_ZFUNC = 8,
    DS_ALPHAREF = 9,
    DS_ALPHAFUNC = 10,
    DS_ALPHABLENDENABLE = 11,
    DS_FOGENABLE = 12,
    DS_FOGCOLOR = 13,
    DS_FOGTABLEMODE = 14,
    DS_FOGSTART = 15,
    DS_FOGEND = 16,
    DS_FOGDENSITY = 17,
    DS_RANGEFOGENABLE = 18,
    DS_STENCILENABLE = 19,
    DS_STENCILFAIL = 20,
    DS_STENCILZFAIL = 21,
    DS_STENCILPASS = 22,
    DS_STENCILFUNC = 23,
    DS_STENCILREF = 24,
    DS_STENCILMASK = 25,
    DS_STENCILWRITEMASK = 26,
    DS_CLIPPING = 27,
    DS_FOGVERTEXMODE = 28,
    DS_CLIPPLANEENABLE = 29,
    DS_MULTISAMPLEANTIALIAS = 30,
    DS_MULTISAMPLEMASK = 31,
    DS_COLORWRITEMASK = 32,
    DS_BLENDOP = 33,
    DS_SCISSORTESTENABLE = 34,
    DS_SLOPESCALEDEPTHBIAS = 35,
    DS_TWOSIDEDSTENCILMODE = 36,
    DS_CCW_STENCILFAIL = 37,
    DS_CCW_STENCILZFAIL = 38,
    DS_CCW_STENCILPASS = 39,
    DS_CCW_STENCILFUNC = 40,
    DS_COLORWRITEMASK1 = 41,
    DS_COLORWRITEMASK2 = 42,
    DS_COLORWRITEMASK3 = 43,
    DS_BLENDFACTOR = 44,
    DS_SRGBWRITEENABLE = 45,
    DS_DEPTHBIAS = 46,
    DS_SEPARATEALPHABLENDENABLE = 47,
    DS_SRCBLENDALPHA = 48,
    DS_DESTBLENDALPHA = 49,
    DS_BLENDOPALPHA = 50,
};

// Device state value tokens returned by Graphics::ParseDeviceStateValue.
enum DeviceStateValueId
{
    ZBUFFERENABLE_FALSE = 0,
    ZBUFFERENABLE_TRUE = 1,
    ZBUFFER_USEW = 2,
    FILL_POINT = 3,
    FILL_WIREFRAME = 4,
    FILL_SOLID = 5,
    SHADE_FLAT = 6,
    SHADE_GOURAUD = 7,
    BLEND_ZERO = 8,
    BLEND_ONE = 9,
    BLEND_SRCCOLOR = 10,
    BLEND_INVSRCCOLOR = 11,
    BLEND_SRCALPHA = 12,
    BLEND_INVSRCALPHA = 13,
    BLEND_DESTALPHA = 14,
    BLEND_INVDESTALPHA = 15,
    BLEND_DESTCOLOR = 16,
    BLEND_INVDESTCOLOR = 17,
    BLEND_SRCALPHASAT = 18,
    BLEND_BLENDFACTOR = 21,
    BLEND_INVBLENDFACTOR = 22,
    CULL_NONE = 23,
    CULL_CW = 24,
    CULL_CCW = 25,
    CMP_NEVER = 26,
    CMP_LESS = 27,
    CMP_EQUAL = 28,
    CMP_LESSEQUAL = 29,
    CMP_GREATER = 30,
    CMP_NOTEQUAL = 31,
    CMP_GREATEREQUAL = 32,
    CMP_ALWAYS = 33,
    FOG_NONE = 34,
    FOG_EXP = 35,
    FOG_EXP2 = 36,
    FOG_LINEAR = 37,
    STENCILOP_KEEP = 38,
    STENCILOP_ZERO = 39,
    STENCILOP_REPLACE = 40,
    STENCILOP_INCRSAT = 41,
    STENCILOP_DECRSAT = 42,
    STENCILOP_INVERT = 43,
    STENCILOP_INCR = 44,
    STENCILOP_DECR = 45,
    BLENDOP_ADD = 46,
    BLENDOP_SUBTRACT = 47,
    BLENDOP_REVSUBTRACT = 48,
    BLENDOP_MIN = 49,
    BLENDOP_MAX = 50,
};

// Sampler state ids returned by Graphics::ParseSamplerStateName.
enum SamplerStateId
{
    SAMP_ADDRESSU = 0,
    SAMP_ADDRESSV = 1,
    SAMP_ADDRESSW = 2,
    SAMP_MAGFILTER = 3,
    SAMP_MINFILTER = 4,
    SAMP_MIPFILTER = 5,
    SAMP_MIPMAPLODBIAS = 6,
    SAMP_MAXMIPLEVEL = 7,
    SAMP_SRGBTEXTURE = 9,
    SAMP_ELEMENTINDEX = 10,
    SAMP_BORDERCOLOR = 11,
};

// Sampler state value tokens returned by Graphics::ParseSamplerStateValue.
enum SamplerStateValueId
{
    TEXADD_WRAP = 0,
    TEXADD_MIRROR = 1,
    TEXADD_CLAMP = 2,
    TEXADD_BORDER = 3,
    TEXADD_MIRRORONCE = 4,
    TEXFILT_NONE = 5,
    TEXFILT_POINT = 6,
    TEXFILT_LINEAR = 7,
    TEXFILT_ANISOTROPIC = 8,
    TEXFILT_PYRAMIDALQUAD = 9,
    TEXFILT_GAUSSIANQUAD = 10,
};

// From src/Rendering/0x00503120_Graphics_SetMaterialGlobalFlag.cpp
// FUNCTION: 0x00503120
void Graphics::SetMaterialGlobalFlag(bool value)
{
    g_materialGlobalFlag = value;
}

// From src/Rendering/0x00503130_Graphics_GetMaterialGlobalFlag.cpp
// FUNCTION: 0x00503130
bool Graphics::GetMaterialGlobalFlag()
{
    return g_materialGlobalFlag;
}

// From src/Rendering/0x005278B0_Graphics_GetDirectDriver.cpp
// FUNCTION: 0x005278B0
Graphics::GraphicsDriver *Graphics::GetDirectDriver(void)
{
    return g_graphics->directDriver;
}

// From src/Rendering/0x005278C0_Graphics_GetCurrentDriver.cpp
// FUNCTION: 0x005278C0
Graphics::GraphicsDriver *__cdecl Graphics::GetCurrentDriver()
{
    unsigned int tid = Multithreading::GetCurrentThreadId();
    if (tid == g_graphicsThreadId)
        return g_graphics->renderThreadDriver;
    return g_graphics->directDriver;
}

// From src/Rendering/0x005278F0_Graphics_GetSubmitDriver.cpp
// FUNCTION: 0x005278F0
Graphics::GraphicsDriver *Graphics::GetSubmitDriver()
{
    return g_graphics->submitDriver;
}

// From src/Rendering/0x00527900_Graphics_SetMultiProcessorMode.cpp
// FUNCTION: 0x00527900
void Graphics::SetMultiProcessorMode(bool multiProcessor)
{
    bool m = multiProcessor;
    Eclipse::IGraphicsInternal *g = g_graphics;
    g_multiProcessorMode = m;
    if (m)
    {
        g->submitDriver = g->threadedDriver;
        return;
    }
    g->submitDriver = g->directDriver;
}

// From src/Rendering/0x00527930_Graphics_SelectRenderThreadDriver.cpp
// FUNCTION: 0x00527930
void __cdecl Graphics::SelectRenderThreadDriver(bool threaded)
{
    Eclipse::IGraphicsInternal *g = g_graphics;
    if (threaded && g_multiProcessorMode)
    {
        g->renderThreadDriver = g->threadedDriver;
        return;
    }
    g->renderThreadDriver = g->directDriver;
}

namespace Graphics
{
class IRenderable;
bool __cdecl CompareRenderablesByZDescending(IRenderable *a, IRenderable *b);
} // namespace Graphics
