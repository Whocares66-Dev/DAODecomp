// The original translation unit of the object 0x004F6A60..0x004F6F30 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GraphicsPCH.h"
#include "Math/MathEpsilon.h"
#define _interlockedbittestandset sdk_interlockedbittestandset
#define _interlockedbittestandreset sdk_interlockedbittestandreset
#define Core FrameBufferCore
#include "Graphics/MaterialSemantic.h"
#include "Graphics/MaterialLogicBlock.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include <intrin.h>
#include <windows.h>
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

namespace Graphics
{
static wchar_t s_buffer[512];
}

namespace Graphics
{
unsigned long long ParseMaterialCategories(const wchar_t *text);

}

// The legacy effects header carries private dependency stand-ins that conflict
// with the consolidated Graphics class and the standard library.
#undef _interlockedbittestandset
#undef _interlockedbittestandreset
#include "ECBase/ECString.h"
#undef Core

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

extern char s_shaderBuffer[0x90];

} // namespace ShadowMaps

} // namespace Renderer

namespace SpeedTree
{
void __cdecl GetInstanceLeafAngles(void *instance, void **outData, unsigned int *outSize);

void __cdecl GetInstanceWindMatrices(void *instance, void **outData, unsigned int *outSize);

} // namespace SpeedTree

extern unsigned char g_depthPassColorWrite;

namespace Renderer
{
namespace ShadowMaps
{
void *__cdecl GetNearPartition();

void *__cdecl GetFarPartition();

} // namespace ShadowMaps

void *__cdecl GetPreallocatedResource(int index);

void *__cdecl GetColorCurveTextureRef();

} // namespace Renderer

extern bool g_forceSimplePixelShader;

extern bool g_materialGlobalFlag;

namespace Multithreading
{
unsigned int GetCurrentThreadId();

}

extern unsigned int g_graphicsThreadId;

extern bool g_multiProcessorMode;

extern __m128 g_fogOverrideColor;

extern float g_fogOverrideIntensity;

extern float g_fogOverrideCap;

extern float g_fogOverrideZenith;

#include "Graphics/Material.h"
#include "Graphics/MaterialTechnique.h"

extern "C" void __cdecl _invalid_parameter_noinfo();

// The verified empty destructor is inline at this call site in the executable.

// the exe calls push_back out of line (0x0049D170, one folded body for 4-byte
// elements)

__forceinline bool validateMaterial(Graphics::Material *m)
{
    int count = m->semantics.size();
    if (count == 0)
        m->isValid = false;
    if (m->defaultSemantic == 0)
        m->isValid = false;
    if (m->isValid)
    {
        unsigned int n = m->semantics.size();
        bool r = false;
        while (n != 0)
        {
            --n;
            if (!(*m->semantics.GetOrDefault(n))->IsValid())
                m->isValid = false;
            else
                r = true;
        }
        m->isValid = r;
        return r;
    }
    return *(volatile bool *)&m->isValid;
}

// From src/Rendering/0x004F6A60_Graphics_MaterialSemantic_GetCategories.cpp
// FUNCTION: 0x004F6660
unsigned __int64 __cdecl Graphics::ParseMaterialCategory(const wchar_t *token)
{
    if (_wcsicmp(token, L"transparent") == 0)
        return 1ui64;
    if (_wcsicmp(token, L"additive") == 0)
        return 2ui64;
    if (_wcsicmp(token, L"opaque") == 0)
        return 4ui64;
    if (_wcsicmp(token, L"punchthrough") == 0)
        return 8ui64;
    if (_wcsicmp(token, L"debug") == 0)
        return 0x10ui64;
    if (_wcsicmp(token, L"primitive") == 0)
        return 0x20ui64;
    if (_wcsicmp(token, L"emitter") == 0)
        return 0x40ui64;
    if (_wcsicmp(token, L"vista") == 0)
        return 0x80ui64;
    if (_wcsicmp(token, L"Occluder") == 0)
        return 0x100ui64;
    if (_wcsicmp(token, L"terrain") == 0)
        return 0x200ui64;
    if (_wcsicmp(token, L"character") == 0)
        return 0x400ui64;
    if (_wcsicmp(token, L"shadowreceiver") == 0)
        return 0x800ui64;
    if (_wcsicmp(token, L"cloth") == 0)
        return 0x1000ui64;
    if (_wcsicmp(token, L"speedtree") == 0)
        return 0x2000ui64;
    if (_wcsicmp(token, L"static1") == 0)
        return 0x4000ui64;
    if (_wcsicmp(token, L"static2") == 0)
        return 0x8000ui64;
    if (_wcsicmp(token, L"static3") == 0)
        return 0x10000ui64;
    if (_wcsicmp(token, L"static0") == 0)
        return 0x20000ui64;
    if (_wcsicmp(token, L"eye") == 0)
        return 0x40000ui64;
    if (_wcsicmp(token, L"hair") == 0)
        return 0x80000ui64;
    if (_wcsicmp(token, L"weapon") == 0)
        return 0x100000ui64;
    if (_wcsicmp(token, L"sky") == 0)
        return 0x200000ui64;
    if (_wcsicmp(token, L"tooloverlay") == 0)
        return 0x400000ui64;
    if (_wcsicmp(token, L"3dgui") == 0)
        return 0x800000ui64;
    if (_wcsicmp(token, L"face") == 0)
        return 0x1000000ui64;
    if (_wcsicmp(token, L"closeup") == 0)
        return 0x2000000ui64;
    if (_wcsicmp(token, L"2dgui") == 0)
        return 0x4000000ui64;
    if (_wcsicmp(token, L"distortion") == 0)
        return 0x8000000ui64;
    if (_wcsicmp(token, L"prop") == 0)
        return 0x10000000ui64;
    if (_wcsicmp(token, L"emittergroup") == 0)
        return 0x20000000ui64;
    if (_wcsicmp(token, L"MultipassHair") == 0)
        return 0x40000000ui64;
    if (_wcsicmp(token, L"Black") == 0)
        return 0x80000000ui64;
    if (_wcsicmp(token, L"distortion_diffuse") == 0)
        return 0x100000000ui64;
    if (_wcsicmp(token, L"emittersplat") == 0)
        return 0x200000000ui64;
    if (_wcsicmp(token, L"water") == 0)
        return 0x400000000ui64;
    if (_wcsicmp(token, L"transparent_body") == 0)
        return 0x800000000ui64;
    if (_wcsicmp(token, L"StaticBlendFlat") == 0)
        return 0x1000000000ui64;
    if (_wcsicmp(token, L"LowLOD") == 0)
        return 0x2000000000ui64;
    return 0;
}

// FUNCTION: 0x004F6A60
__int64 Graphics::MaterialSemantic::GetCategories()
{
    return categories;
}

// FUNCTION: 0x004F6A70
bool Graphics::MaterialSemantic::IsValid()
{
    return isValid;
}

// From src/Rendering/0x004F6A80_Graphics_MaterialSemantic_GetTechnique.cpp
// FUNCTION: 0x004F6A80
Graphics::MaterialTechnique *Graphics::MaterialSemantic::GetTechnique()
{
    return selectedTechnique;
}

// FUNCTION: 0x004F6A90
int Graphics::Material::GetSerial()
{
    return serial;
}

// folded in the exe with Stub::AssignWString_0x1C (0x0057F630)
void Graphics::Material::SetName(const ECBase::ECString &newName)
{
    name = newName;
}

// From src/Rendering/0x004F6AA0_Graphics_MaterialSemantic_SetTechniqueTree.cpp
// FUNCTION: 0x004F6AA0
void Graphics::MaterialSemantic::SetTechniqueTree(MaterialLogicBlock *tree)
{
    if (!techniqueTree)
        techniqueTree = tree;
}

// From src/Rendering/0x004F6AB0_Graphics_MaterialSemantic_SelectTechnique.cpp
// FUNCTION: 0x004F6AB0
void Graphics::MaterialSemantic::SelectTechnique()
{
    void *dev = D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver();
    selectedTechnique = static_cast<MaterialTechnique *>(techniqueTree->SelectTechnique(dev));
}

// From src/Rendering/0x004F6AD0_Graphics_MaterialSemantic_NotifyPasses.cpp
// FUNCTION: 0x004F6AD0
void Graphics::MaterialSemantic::NotifyPasses(void *arg)
{
    if (techniqueTree)
        techniqueTree->VisitShaders(arg);
}

// From src/Rendering/0x004F6AE0_Graphics_MaterialSemantic_AddCategories.cpp
// FUNCTION: 0x004F6AE0
void Graphics::MaterialSemantic::AddCategories(unsigned int low, unsigned int high)
{
    categoriesLow |= low;
    categoriesHigh |= high;
}

// From src/Rendering/0x004F6B00_Graphics_MaterialSemantic_RemoveCategories.cpp
// FUNCTION: 0x004F6B00
void Graphics::MaterialSemantic::RemoveCategories(unsigned int low, unsigned int high)
{
    categoriesLo &= ~low;
    categoriesHi &= ~high;
}

// From src/Rendering/0x004F6B40_Graphics_ParseMaterialCategories.cpp
// FUNCTION: 0x004F6B40
unsigned long long __cdecl Graphics::ParseMaterialCategories(const wchar_t *list)
{
    union {
        unsigned long long q;
        struct
        {
            unsigned lo, hi;
        } p;
    } r;
    r.p.lo = 0;
    r.p.hi = 0;
    int n = wcslen(list);
    if ((unsigned)n >= 0x200)
        n = 0x1ff;
    memcpy(s_buffer, list, n * 2);
    s_buffer[n] = 0;
    wchar_t *tok = wcstok(s_buffer, L", ");
    while (tok != 0)
    {
        unsigned long long v = ParseMaterialCategory(tok);
        r.p.lo |= (unsigned)v;
        r.p.hi |= (unsigned)(v >> 32);
        tok = wcstok(0, L", ");
    }
    return r.q;
}

int Graphics::MaterialSemantic::s_nextInstanceId;

int Graphics::MaterialSemantic::s_nextNameId;

WStringMap<int> Graphics::MaterialSemantic::s_idsByName(-1);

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

// From src/Rendering/0x004F6BC0_Graphics_MaterialSemantic_MaterialSemantic.cpp
// FUNCTION: 0x004F6BC0
Graphics::MaterialSemantic::MaterialSemantic()
{
    isValid = true;
    techniqueTree = 0;
    selectedTechnique = 0;
    instanceId = s_nextInstanceId;
    categoriesLow = 0;
    categoriesHigh = 0;
    id = -1;
    s_nextInstanceId += isValid;
}

// From src/Rendering/0x004F6C40_Graphics_MaterialSemantic_MaterialSemantic.cpp
// FUNCTION: 0x004F6C40
Graphics::MaterialSemantic::~MaterialSemantic()
{
    if (techniqueTree)
    {
        delete techniqueTree;
        techniqueTree = 0;
    }
}

// From src/Rendering/0x004F6CD0_Graphics_MaterialSemantic_Validate.cpp
// FUNCTION: 0x004F6CD0
bool Graphics::MaterialSemantic::Validate()
{
    bool result = false;
    if (*(unsigned int *)((char *)&name + 20) == 0)
        isValid = false;
    if (techniqueTree == 0 || !techniqueTree->IsValid())
        isValid = false;
    if (selectedTechnique == 0)
        isValid = result;
    else
        result = isValid;
    return result;
}

// From
// src/Rendering/0x004F6D10_Graphics_MaterialSemantic_GetMemoryFootprint.cpp
// FUNCTION: 0x004F6D10
void Graphics::MaterialSemantic::GetMemoryFootprint(int *first, int *second)
{
    int *p1 = first;
    *p1 = 0;
    int *p2 = second;
    *p2 = 0;
    *p1 = *p1 + 0x40;
    *p1 = *p1 + *(unsigned int *)((char *)&name + 20) * 2;
    techniqueTree->GetMemoryFootprint(reinterpret_cast<int *>(&first), reinterpret_cast<int *>(&second));
    *p1 = *p1 + (int)first;
    *p2 = *p2 + (int)second;
}

// From src/Rendering/0x004F6D60_Graphics_MaterialSemantic_SetCategories.cpp
// FUNCTION: 0x004F6D60
void Graphics::MaterialSemantic::SetCategories(const ECBase::ECString &list)
{
    if (!list.empty())
        categories = ParseMaterialCategories(list.c_str());
}

// From src/Rendering/0x004F6DA0_Graphics_MaterialSemantic_NameToId.cpp
// FUNCTION: 0x004F6DA0
int Graphics::MaterialSemantic::NameToId(const ECBase::ECString &name)
{
    ECBase::ECString lower = name.ToLowerAscii();
    int id = s_idsByName.GetOrDefault(lower);
    if (id != -1)
        return id;
    if (s_idsByName.Insert(lower, s_nextNameId))
    {
        int r = s_nextNameId + 1;
        s_nextNameId = r;
        return r - 1;
    }
    return -1;
}

// From src/Rendering/0x004F6E80_Graphics_MaterialSemantic_SetName.cpp
// FUNCTION: 0x004F6E80
void Graphics::MaterialSemantic::SetName(const ECBase::ECString &n)
{
    name = n;
    id = NameToId(name);
}

// folded in the exe with Stub::GetDword_0x3C (0x004F6A90)
int Graphics::MaterialSemantic::GetId()
{
    return id;
}

// folded in the exe with Stub::GetAddress_0x4 (0x006EF100)
ECBase::ECString *Graphics::MaterialSemantic::GetName()
{
    return &name;
}
