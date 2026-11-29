// The legacy effects header carries private dependency stand-ins that conflict
// with the consolidated Graphics class and the standard library.
#include <intrin.h>
#define _interlockedbittestandset sdk_interlockedbittestandset
#define _interlockedbittestandreset sdk_interlockedbittestandreset
#include <windows.h>
#undef _interlockedbittestandset
#undef _interlockedbittestandreset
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

class Graphics::MaterialParam
{
  public:
    virtual ~MaterialParam();
    virtual void GetMemoryFootprint(int *own, int *children);
    virtual unsigned short GetSamplerIndex();
    virtual void SetSamplerIndex(unsigned short index);
    virtual void vf10(); // Unused GetSamplerName slot.
    virtual bool Apply(void *vs, void *ps, void *unknown, void *driver);
    virtual int GetType();
    virtual void *GetValueReference();
    virtual void SetValue(const void *data, unsigned int size, MaterialParameterBlock *block);
    int pad4[6];
    unsigned char flag1C;
    bool flag;
    unsigned short unk1E;
    int usage;
};
#define Core FrameBufferCore
#include "Renderer/FrameBufferEffects.h"
#undef Core

extern "C" int __cdecl _wcsicmp(const wchar_t *, const wchar_t *);

extern "C" void *__cdecl memcpy(void *dst, const void *src, size_t count);

extern "C" wchar_t *__cdecl wcstok(wchar_t *string, const wchar_t *delimiters);

void __cdecl _invalid_parameter_noinfo();

class ShaderParam
{
  public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08(void *m, int size, int arg);
};

class ShaderParameter
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20(void *data, int size, int arg4);
};

extern float g_sceneFocalPlane;

class ColorParameter
{
  public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void SetValues(void *values, int count, int arg);
};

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
extern char s_shaderBuffer[0x90];
}
} // namespace Renderer

namespace SpeedTree
{
void __cdecl GetInstanceLeafAngles(void *instance, void **outData, unsigned int *outSize);
}

namespace SpeedTree
{
void __cdecl GetInstanceWindMatrices(void *instance, void **outData, unsigned int *outSize);
}

#include "GraphicsStructures/Object.h"

extern bool g_depthPassColorWrite;

namespace Renderer
{
class ProbeSource
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual LightState *GetLightState();
};
} // namespace Renderer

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

#include "ECBase/ECDynArray.h"
class Provider;

__declspec(align(16)) struct Vec4
{
    float x;
    float y;
    float z;
    float w;
    Vec4 &operator=(const Vec4 &o)
    {
        if (this != &o)
        {
            const int *s = (const int *)&o;
            int *d = (int *)this;
            d[0] = s[0];
            d[1] = s[1];
            d[2] = s[2];
            d[3] = s[3];
        }
        return *this;
    }
};

struct Holder
{
    char pad[0x80];
    ECBase::ECDynArray<Provider *> vec; // +0x80
    char pad2[0xe4 - 0x80 - 0x10];
    int index;
    __forceinline int GetIndex()
    {
        if (this == 0)
        {
            return -1;
        }
        return index;
    }
};

class Provider
{
  public:
    virtual void s0();
    virtual void s1();
    virtual void Provide(Vec4 *v);
};

namespace std
{
template <> vector<Math::Float4>::vector(size_type count);
template <> vector<Math::Float4>::~vector();
template <> void vector<Math::Float4>::resize(size_type count);
} // namespace std

struct VectorStorage
{
    int pad;
    Math::Float4 *first, *last, *end;
};

__forceinline float *ConstAt0(std::vector<Math::Float4> &v)
{
    if (((VectorStorage *)&v)->first == 0 || ((VectorStorage *)&v)->last - ((VectorStorage *)&v)->first == 0)
        return (float *)&ECBase::ECDynArray<Math::VectorUA4f>::s_default;
    if (!((unsigned int)(((VectorStorage *)&v)->last - ((VectorStorage *)&v)->first) > 0u))
        _invalid_parameter_noinfo();
    return (float *)((VectorStorage *)&v)->first;
}

__forceinline float *ConstAt1(std::vector<Math::Float4> &v)
{
    unsigned n = ((VectorStorage *)&v)->first == 0 ? 0 : ((VectorStorage *)&v)->last - ((VectorStorage *)&v)->first;
    return n > 1 ? (float *)(((VectorStorage *)&v)->first + 1)
                 : (float *)&ECBase::ECDynArray<Math::VectorUA4f>::s_default;
}

__forceinline Math::Float4 *Data(std::vector<Math::Float4> &v)
{
    unsigned n = ((VectorStorage *)&v)->first == 0 ? 0 : ((VectorStorage *)&v)->last - ((VectorStorage *)&v)->first;
    if (n)
    {
        Math::Float4 *ptr = ((VectorStorage *)&v)->first;
        if (ptr > ((VectorStorage *)&v)->last)
            _invalid_parameter_noinfo();
        if (ptr >= ((VectorStorage *)&v)->last)
            _invalid_parameter_noinfo();
        return ptr;
    }
    else
    {
        return 0;
    }
}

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

// From src/Rendering/0x004F6660_Graphics_ParseMaterialCategory.cpp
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

// From src/Rendering/0x004F6B40_Graphics_ParseMaterialCategories.cpp
// FUNCTION: 0x004F6B40
unsigned long long __cdecl Graphics::ParseMaterialCategories(const wchar_t *list)
{
    static wchar_t s_buffer[512];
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

__forceinline wchar_t ResourceNameCharAt(const ECBase::ECString &name, unsigned i)
{
    if (i <= name.GetLength())
        return name.textref()[i];
    return 0;
}

// From src/Rendering/0x004F7AA0_Graphics_IsValidResourceName.cpp
// FUNCTION: 0x004F7AA0
bool __cdecl Graphics::IsValidResourceName(const ECBase::ECString &name)
{
    unsigned length = name.GetLength();
    for (unsigned i = 0; i < length; ++i)
    {
        unsigned c = ResourceNameCharAt(name, i);
        if (!((c >= '0' && c <= '9') || (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || c == '_' || c == '-' ||
              c == '(' || c == ')' || c == '.'))
            return false;
    }
    return true;
}

struct __declspec(align(16)) MatrixStorage
{
    Math::Float4 row0, row1, row2, row3;
};

// From src/Rendering/0x004F85D0_Graphics_ProvideMatrixParameter.cpp
// FUNCTION: 0x004F85D0
bool __cdecl Graphics::ProvideMatrixParameter(int usageId, void *renderContext, void *parameter, int arg4)
{
    bool bl = false;
    MatrixStorage local350Value;
    Math::Matrix4x4f &local350 = *(Math::Matrix4x4f *)&local350Value;
    MatrixStorage local290Value;
    Math::Matrix4x4f &local290 = *(Math::Matrix4x4f *)&local290Value;
    MatrixStorage tempsValue[9];
    Math::Matrix4x4f *temps = (Math::Matrix4x4f *)tempsValue;
    MatrixStorage local2d0Value;
    Math::Matrix4x4f &local2d0 = *(Math::Matrix4x4f *)&local2d0Value;
    MatrixStorage local310Value;
    Math::Matrix4x4f &local310 = *(Math::Matrix4x4f *)&local310Value;

    switch (usageId)
    {
    case 0x22:
        bl = true;
    case 0x21:
        local350 = *(Math::Matrix4x4f *)renderContext;
        break;
    case 0x24:
        bl = true;
    case 0x23:
        local350 = *(Math::Matrix4x4f *)((Renderer::RenderContext *)renderContext)->GetViewMatrix();
        break;
    case 0x26:
        bl = true;
    case 0x25:
        local350 = *(Math::Matrix4x4f *)((Renderer::RenderContext *)renderContext)->GetViewMatrix();
        local350 = *(Math::Matrix4x4f *)local350.InverseRigid((float *)&temps[3]);
        break;
    case 2:
        bl = true;
    case 1:
        local350 = *(Math::Matrix4x4f *)((char *)renderContext + 0x40);
        break;
    case 4:
        bl = true;
    case 3:
        local350 = *(Math::Matrix4x4f *)((char *)renderContext + 0x80);
        break;
    case 6:
        bl = true;
    case 5:
        local350 =
            *(Math::Matrix4x4f *)((Math::Matrix4x4f *)((char *)renderContext + 0x80))->InverseRigid((float *)&temps[8]);
        break;
    case 8:
        bl = true;
    case 7:
        local350 = *Math::Matrix4x4f::Multiply(
            &temps[0],
            Math::Matrix4x4f::Multiply(&temps[5], (Math::Matrix4x4f *)renderContext,
                                       (Math::Matrix4x4f *)((Renderer::RenderContext *)renderContext)->GetViewMatrix()),
            (Math::Matrix4x4f *)((char *)renderContext + 0x80));
        break;
    case 10:
        bl = true;
    case 9:
        local350 = *Math::Matrix4x4f::Multiply(
            &temps[7], (Math::Matrix4x4f *)((Renderer::RenderContext *)renderContext)->GetViewMatrix(),
            (Math::Matrix4x4f *)((char *)renderContext + 0x80));
        break;
    case 12:
        bl = true;
    case 11:
        local350 = *(Math::Matrix4x4f *)Math::Matrix4x4f::Multiply(
                        &temps[2], (Math::Matrix4x4f *)((Renderer::RenderContext *)renderContext)->GetViewMatrix(),
                        (Math::Matrix4x4f *)((char *)renderContext + 0x80))
                        ->InverseRigid((float *)&temps[1]);
        break;
    case 0x27:
        local350 = *Math::Matrix4x4f::Multiply(
            &temps[4], (Math::Matrix4x4f *)renderContext,
            (Math::Matrix4x4f *)((Renderer::RenderContext *)renderContext)->GetViewMatrix());
        break;
    case 14:
        bl = true;
    case 13:
        local2d0 = *Math::Matrix4x4f::Multiply(
            &temps[6], (Math::Matrix4x4f *)((Renderer::RenderContext *)renderContext)->GetViewMatrix(),
            (Math::Matrix4x4f *)((char *)renderContext + 0x80));
        local310 = *(Math::Matrix4x4f *)Math::Matrix4x4f::GetIdentity();
        local310.row0.w = local2d0.row0.w;
        local310.row1.w = local2d0.row1.w;
        local310.row2.w = local2d0.row2.w;
        local350 = *Math::Matrix4x4f::Multiply(&local290, (Math::Matrix4x4f *)renderContext, &local310);
        break;
    case 0x13:
        local350 = *(Math::Matrix4x4f *)((Renderer::RenderContext *)renderContext)->GetCurrentShaderParam();
        break;
    default:
        return false;
    }
    if (bl)
    {
        Math::Matrix4x4f *t = local350.Transpose(&local290);
        *(__m128 *)&local350.row0 = *(__m128 *)&t->row0;
        *(__m128 *)&local350.row1 = *(__m128 *)&t->row1;
        *(__m128 *)&local350.row2 = *(__m128 *)&t->row2;
        *(__m128 *)&local350.row3 = *(__m128 *)&t->row3;
    }
    ((ShaderParam *)parameter)->vf08(&local350, 0x40, arg4);
    return true;
}

// From src/Rendering/0x004F88C0_Graphics_ProvideFloatParameter.cpp
// FUNCTION: 0x004F88C0
bool __cdecl Graphics::ProvideFloatParameter(int usageId, void *renderContext, void *parameter, int arg4)
{
    float value;
    switch (usageId)
    {
    case 0x29:
        value = (float)g_graphics->applicationTime;
        break;
    case 0x2a:
        value = g_sceneFocalPlane;
        break;
    case 0x2b:
        value = g_graphics->frameSeconds;
        break;
    case 0xf:
        value = *(float *)((char *)renderContext + 0xe0);
        break;
    case 0x13: {
        Renderer::RenderContext *rc = (Renderer::RenderContext *)renderContext;
        Renderer::FBFloat32Resource *res = (Renderer::FBFloat32Resource *)rc->GetCurrentShaderParam();
        value = res->GetValue();
        break;
    }
    default:
        return false;
    }
    ((ShaderParameter *)parameter)->vf20(&value, 4, arg4);
    return true;
}

// From src/Rendering/0x004F8970_Graphics_ProvideColorParameter.cpp
// FUNCTION: 0x004F8970
bool Graphics::ProvideColorParameter(int usageId, void *renderContext, void *parameter, int arg4)
{
    ColorValue v = {0.0f, 0.0f, 0.0f, 0.0f};
    switch (usageId)
    {
    case 0x10: {
        char *rc = (char *)renderContext;
        *(int *)&v.x = *(int *)(rc + 0xd0);
        *(int *)&v.y = *(int *)(rc + 0xd4);
        *(int *)&v.z = *(int *)(rc + 0xd8);
        *(int *)&v.w = *(int *)(rc + 0xdc);
        break;
    }
    case 0x13: {
        Renderer::RenderContext *rc = (Renderer::RenderContext *)renderContext;
        int *sp = (int *)rc->GetCurrentShaderParam();
        *(int *)&v.x = sp[0];
        *(int *)&v.y = sp[1];
        *(int *)&v.z = sp[2];
        *(int *)&v.w = sp[3];
        break;
    }
    default:
        return false;
    }
    ColorParameter *p = (ColorParameter *)parameter;
    p->SetValues(&v, 0x10, arg4);
    return true;
}

// From src/Rendering/0x004F8A10_Graphics_ProvideBufferParameter.cpp
// FUNCTION: 0x004F8A10
bool __cdecl Graphics::ProvideBufferParameter(int usage, bool flag, void *renderContext, void **outData,
                                              unsigned int *outSize)
{
    switch (usage)
    {
    case 0x12:
        *outData = *(void **)(*(char **)((char *)renderContext + 0xe4) + 0x1b0);
        *outSize = (unsigned int)*(unsigned short *)(*(char **)((char *)renderContext + 0xe4) + 0x1b4) << 4;
        return true;
    case 0x2c: {
        Eclipse::IGraphicsInternal *g = g_graphics;
        ((Graphics::ISceneInstance *)g->GetCurrentScene())->GetSkyParameters(outData, outSize);
        return true;
    }
    case 0x2d: {
        Eclipse::IGraphicsInternal *g = g_graphics;
        ((Graphics::ISceneInstance *)g->GetCurrentScene())->GetCloudParameters(outData, outSize);
        return true;
    }
    case 0x2e: {
        Eclipse::IGraphicsInternal *g = g_graphics;
        ((Graphics::ISceneInstance *)g->GetCurrentScene())->GetFogParameters(outData, outSize);
        return true;
    }
    case 0x2f: {
        Eclipse::IGraphicsInternal *g = g_graphics;
        ((Graphics::ISceneInstance *)g->GetCurrentScene())->GetWaterFogParameters(outData, (int *)outSize);
        return true;
    }
    case 0x11: {
        Graphics::IRenderableNode *e8 = (Graphics::IRenderableNode *)*(void **)((char *)renderContext + 0xe8);
        Renderer::LightState *pLVar2 = (Renderer::LightState *)e8->GetLightState();
        if (pLVar2 != 0)
        {
            pLVar2->ProvideLightParams(*(void **)((char *)renderContext + 0xe8), outData, outSize,
                                       static_cast<Renderer::RenderContext *>(renderContext)->ambientColor);
            return true;
        }
        break;
    }
    case 0x1b: {
        Renderer::LightState *pLVar2 =
            (Renderer::LightState *)((Graphics::IRenderableNode *)*(void **)((char *)renderContext + 0xe8))
                ->GetLightState();
        if (pLVar2 != 0)
        {
            pLVar2->ProvideLightProbeIrradiance(*(void **)((char *)renderContext + 0xe8), outData, outSize,
                                                static_cast<Renderer::RenderContext *>(renderContext)->ambientColor);
            return true;
        }
        break;
    }
    case 0x1c:
        SpeedTree::GetInstanceWindMatrices(static_cast<Renderer::RenderContext *>(renderContext)->speedTreeInstance,
                                           outData, outSize);
        return true;
    case 0x1d:
        SpeedTree::GetInstanceLeafAngles(static_cast<Renderer::RenderContext *>(renderContext)->speedTreeInstance,
                                         outData, outSize);
        return true;
    case 0x16: {
        void *pvVar3 = Renderer::ShadowMaps::GetCurrentPartition();
        if (pvVar3 != 0)
        {
            *outData = (char *)pvVar3 + 0x40;
            *outSize = 0x40;
            return true;
        }
        break;
    }
    case 0x19:
        *outData = Renderer::ShadowMaps::s_shaderBuffer;
        *outSize = 0x90;
        return true;
    case 0x14: {
        void *pvVar3 = (void *)((Renderer::RenderContext *)renderContext)->GetCurrentShaderParam();
        *outData = pvVar3;
        return true;
    }
    case 0x15: {
        Renderer::LightState *pLVar2 =
            (Renderer::LightState *)((Graphics::IRenderableNode *)*(void **)((char *)renderContext + 0xe8))
                ->GetLightState();
        Renderer::ShaderControlBooleans *sb =
            (Renderer::ShaderControlBooleans *)((Graphics::IRenderableNode *)*(void **)((char *)renderContext + 0xe8))
                ->GetMaterialInstance();
        if (pLVar2 != 0)
        {
            pLVar2->SetShaderControlBooleans(sb, flag);
        }
        Graphics::IBaseObject *owner =
            ((Graphics::IRenderableNode *)*(void **)((char *)renderContext + 0xe8))->GetOwnerObject();
        GraphicsStructures::Object *object = static_cast<GraphicsStructures::Object *>(owner);
        sb->SetBoolean(4, flag, *(bool *)((char *)object + 0x2fc));
        sb->SetBoolean(5, flag, g_depthPassColorWrite);
        sb->GetData(outData, outSize);
        return true;
    }
    }
    return false;
}

// From src/Rendering/0x004F8CE0_Graphics_ProvideTextureParameter.cpp
// FUNCTION: 0x004F8CE0
bool __cdecl Graphics::ProvideTextureParameter(int usage, void *renderContext, void **outData, unsigned int *outSize)
{
    void *pvVar1;
    switch (usage)
    {
    case 0x1a: {
        Renderer::LightState *ls =
            reinterpret_cast<Renderer::ProbeSource *>(((Renderer::RenderContext *)renderContext)->probe)
                ->GetLightState();
        if (ls == 0)
            goto fail;
        ls->ProvideLightProbeCube(outData, outSize,
                                  static_cast<Renderer::RenderContext *>(renderContext)->ambientColor);
        return true;
    }
    case 0x17:
        pvVar1 = Renderer::ShadowMaps::GetNearPartition();
        if (pvVar1 == 0)
            goto fail;
        pvVar1 = (void *)(*(int *)((char *)pvVar1 + 0x6a0) + 0x58);
        break;
    case 0x18:
        pvVar1 = Renderer::ShadowMaps::GetFarPartition();
        if (pvVar1 == 0)
            goto fail;
        pvVar1 = (void *)(*(int *)((char *)pvVar1 + 0x6a0) + 0x58);
        break;
    case 0x14:
        pvVar1 = (void *)((Renderer::RenderContext *)renderContext)->GetCurrentShaderParam();
        break;
    case 0x31:
        pvVar1 = Renderer::GetPreallocatedResource(1);
        pvVar1 = (void *)((char *)pvVar1 + 0x58);
        break;
    case 0x32:
        pvVar1 = Renderer::GetColorCurveTextureRef();
        break;
    default:
        goto fail;
    }
    *outData = pvVar1;
    *outSize = 8;
    return true;
fail:
    return false;
}

// Out of line in the exe for this element (0x004F8DC0), defined after
// ProvideVector4Parameter, its caller.
template <> void *ECBase::ECDynArray<Provider *>::At(unsigned int n);

// From src/Rendering/0x004F8DF0_Graphics_ProvideVector4Parameter.cpp
// FUNCTION: 0x004F8DF0
bool __cdecl Graphics::ProvideVector4Parameter(int usageId, void *renderContext, Sink *parameter, int arg4)
{
    Vec4 v;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    v.w = 1.0f;
    Vec4 *pfVar2;
    switch (usageId)
    {
    case 0x28:
        pfVar2 = (Vec4 *)((Renderer::RenderContext *)renderContext)->GetCameraPosition();
        v = *pfVar2;
        break;
    case 0x13:
        pfVar2 = (Vec4 *)((Renderer::RenderContext *)renderContext)->GetCurrentShaderParam();
        v = *pfVar2;
        break;
    case 0x30:
        v.x = (float)(unsigned)Renderer::FrameBufferEffects::s_mainWidth;
        v.y = (float)(unsigned)Renderer::FrameBufferEffects::s_mainHeight;
        v.z = Renderer::FrameBufferEffects::s_viewportScaleX;
        v.w = Renderer::FrameBufferEffects::s_viewportScaleY;
        break;
    case 0x1e: {
#define HOLD (*(Holder **)(*(int *)((int)renderContext + 0xe4) + 0x154))
        Holder *h = HOLD;
        int uVar3 = h ? h->index : -1;
        _ReadWriteBarrier();
        bool valid = uVar3 >= 0;
        volatile int savedIndex = uVar3;
        if (valid)
        {
            Provider **piVar4 = (Provider **)h->vec.At(uVar3);
            if (*piVar4 != 0)
            {
                (*piVar4)->Provide(&v);
            }
        }
        v.w = (float)(int &)savedIndex;
        break;
    }
    default:
        return false;
    }
    parameter->Set(&v, 0x10, arg4);
    return true;
}

// From src/Rendering/0x004F8F50_Graphics_ProvideRemoteMaterialParams.cpp
// FUNCTION: 0x004F8F50
bool __cdecl Graphics::ProvideRemoteMaterialParams(int usageId, void *renderContext, void *parameter, int arg4)
{
    static ECBase::ECDynArray<Math::Float4> s_constants(0u);
    if (usageId != 0x1f)
        return false;

    char *src = *(char **)(*(char **)(*(char **)((char *)renderContext + 0xe4) + 0x154) + 0x2f8);

    Math::VectorUA4f local_1c(1.0f, 1.0f, 1.0f, 1.0f);
    Math::VectorUA4f local_2c(1.0f, 1.0f, 1.0f, 1.0f);
    float f08 = 1.0f;
    float &f40 = *(float *)&renderContext;
    float &f3c = *(float *)&usageId;
    f40 = 0.0f;
    f08 = 1.0f;
    f3c = 0.0f;
    if (src != 0)
    {
        if (*(char **)(src + 0x38) != 0)
            local_2c.Math::VectorUA4f::VectorUA4f(*(char **)(src + 0x38) + 0x2d4);
        local_1c.Math::VectorUA4f::VectorUA4f(src);
        f40 = *(float *)(src + 0x34);
        f08 = *(float *)(src + 0x2c);
        if (*(src + 0x30) != 0)
            f3c = 1.0f;
        else
            f3c = 0.0f;
    }

    s_constants.resize(2);

    ConstAt0(s_constants)[0] = local_1c.x * local_2c.x;
    ConstAt0(s_constants)[1] = local_1c.y * local_2c.y;
    ConstAt0(s_constants)[2] = local_1c.z * local_2c.z;
    ConstAt0(s_constants)[3] = local_2c.w;
    ConstAt1(s_constants)[0] = f40;
    ConstAt1(s_constants)[1] = f08;
    ConstAt1(s_constants)[2] = f3c;
    ConstAt1(s_constants)[3] = 1.0f;

    Math::Float4 *ptr = Data(s_constants);
    ((ColorParameter *)parameter)->SetValues(ptr, 0x20, arg4);
    return true;
}

// From src/Rendering/0x004F9250_Graphics_ProvideShaderParameter.cpp
// FUNCTION: 0x004F9250
bool __cdecl Graphics::ProvideShaderParameter(Graphics::MaterialParam *param, Renderer::RenderContext *renderContext,
                                              Graphics::MaterialParameterBlock *passBlock)
{
    void *outData;
    // The byte flag dies before the callee writes the output size.
    union {
        unsigned int size;
        bool flag;
    } resourceSize;
    Graphics::MaterialParam *parameter = param;
    int usage = parameter->usage;
    if (usage != 0)
    {
        int type = parameter->GetType();
        void *data = parameter->GetValueReference();
        renderContext->SetCurrentShaderParam(data);
        switch (type)
        {
        case 5:
            return Graphics::ProvideMatrixParameter(usage, (Math::Matrix4x4f *)renderContext, parameter,
                                                    (int)passBlock);
        case 1:
            return Graphics::ProvideFloatParameter(usage, (Math::Matrix4x4f *)renderContext, parameter, (int)passBlock);
        case 4:
            return Graphics::ProvideColorParameter(usage, (Math::Matrix4x4f *)renderContext, parameter, (int)passBlock);
        case 2:
            return Graphics::ProvideVector4Parameter(usage, (Math::Matrix4x4f *)renderContext, (Sink *)parameter,
                                                     (int)passBlock);
        case 7: {
            resourceSize.flag = parameter->flag;
            if (Graphics::ProvideBufferParameter(usage, resourceSize.flag, (Math::Matrix4x4f *)renderContext, &outData,
                                                 &resourceSize.size))
            {
                parameter->SetValue(outData, resourceSize.size, passBlock);
                return true;
            }
            return false;
        }
        case 0: {
            if (Graphics::ProvideTextureParameter(usage, (Math::Matrix4x4f *)renderContext, &outData,
                                                  &resourceSize.size))
            {
                parameter->SetValue(outData, resourceSize.size, passBlock);
                return true;
            }
            return false;
        }
        case 3:
            return Graphics::ProvideRemoteMaterialParams(usage, (Math::Matrix4x4f *)renderContext, parameter,
                                                         (int)passBlock);
        default:
            return false;
        }
    }
    return false;
}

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

// From src/Rendering/0x004F93B0_Graphics_ParseDeviceStateName.cpp
// FUNCTION: 0x004F93B0
int __stdcall Graphics::ParseDeviceStateName(ECBase::ECString *name)
{
    if (*name == L"DS_ZENABLE")
        return DS_ZENABLE;
    if (*name == L"DS_FILLMODE")
        return DS_FILLMODE;
    if (*name == L"DS_SHADEMODE")
        return DS_SHADEMODE;
    if (*name == L"DS_ZWRITEENABLE")
        return DS_ZWRITEENABLE;
    if (*name == L"DS_ALPHATESTENABLE")
        return DS_ALPHATESTENABLE;
    if (*name == L"DS_SRCBLEND")
        return DS_SRCBLEND;
    if (*name == L"DS_DESTBLEND")
        return DS_DESTBLEND;
    if (*name == L"DS_CULLMODE")
        return DS_CULLMODE;
    if (*name == L"DS_ZFUNC")
        return DS_ZFUNC;
    if (*name == L"DS_ALPHAREF")
        return DS_ALPHAREF;
    if (*name == L"DS_ALPHAFUNC")
        return DS_ALPHAFUNC;
    if (*name == L"DS_ALPHABLENDENABLE")
        return DS_ALPHABLENDENABLE;
    if (*name == L"DS_FOGENABLE")
        return DS_FOGENABLE;
    if (*name == L"DS_FOGCOLOR")
        return DS_FOGCOLOR;
    if (*name == L"DS_FOGTABLEMODE")
        return DS_FOGTABLEMODE;
    if (*name == L"DS_FOGSTART")
        return DS_FOGSTART;
    if (*name == L"DS_FOGEND")
        return DS_FOGEND;
    if (*name == L"DS_FOGDENSITY")
        return DS_FOGDENSITY;
    if (*name == L"DS_RANGEFOGENABLE")
        return DS_RANGEFOGENABLE;
    if (*name == L"DS_STENCILENABLE")
        return DS_STENCILENABLE;
    if (*name == L"DS_STENCILFAIL")
        return DS_STENCILFAIL;
    if (*name == L"DS_STENCILZFAIL")
        return DS_STENCILZFAIL;
    if (*name == L"DS_STENCILPASS")
        return DS_STENCILPASS;
    if (*name == L"DS_STENCILFUNC")
        return DS_STENCILFUNC;
    if (*name == L"DS_STENCILREF")
        return DS_STENCILREF;
    if (*name == L"DS_STENCILMASK")
        return DS_STENCILMASK;
    if (*name == L"DS_STENCILWRITEMASK")
        return DS_STENCILWRITEMASK;
    if (*name == L"DS_CLIPPING")
        return DS_CLIPPING;
    if (*name == L"DS_FOGVERTEXMODE")
        return DS_FOGVERTEXMODE;
    if (*name == L"DS_CLIPPLANEENABLE")
        return DS_CLIPPLANEENABLE;
    if (*name == L"DS_MULTISAMPLEANTIALIAS")
        return DS_MULTISAMPLEANTIALIAS;
    if (*name == L"DS_MULTISAMPLEMASK")
        return DS_MULTISAMPLEMASK;
    if (*name == L"DS_COLORWRITEMASK")
        return DS_COLORWRITEMASK;
    if (*name == L"DS_BLENDOP")
        return DS_BLENDOP;
    if (*name == L"DS_SCISSORTESTENABLE")
        return DS_SCISSORTESTENABLE;
    if (*name == L"DS_SLOPESCALEDEPTHBIAS")
        return DS_SLOPESCALEDEPTHBIAS;
    if (*name == L"DS_TWOSIDEDSTENCILMODE")
        return DS_TWOSIDEDSTENCILMODE;
    if (*name == L"DS_CCW_STENCILFAIL")
        return DS_CCW_STENCILFAIL;
    if (*name == L"DS_CCW_STENCILZFAIL")
        return DS_CCW_STENCILZFAIL;
    if (*name == L"DS_CCW_STENCILPASS")
        return DS_CCW_STENCILPASS;
    if (*name == L"DS_CCW_STENCILFUNC")
        return DS_CCW_STENCILFUNC;
    if (*name == L"DS_COLORWRITEMASK1")
        return DS_COLORWRITEMASK1;
    if (*name == L"DS_COLORWRITEMASK2")
        return DS_COLORWRITEMASK2;
    if (*name == L"DS_COLORWRITEMASK3")
        return DS_COLORWRITEMASK3;
    if (*name == L"DS_BLENDFACTOR")
        return DS_BLENDFACTOR;
    if (*name == L"DS_SRGBWRITEENABLE")
        return DS_SRGBWRITEENABLE;
    if (*name == L"DS_DEPTHBIAS")
        return DS_DEPTHBIAS;
    if (*name == L"DS_SEPARATEALPHABLENDENABLE")
        return DS_SEPARATEALPHABLENDENABLE;
    if (*name == L"DS_SRCBLENDALPHA")
        return DS_SRCBLENDALPHA;
    if (*name == L"DS_DESTBLENDALPHA")
        return DS_DESTBLENDALPHA;
    return (*name == L"DS_BLENDOPALPHA") ? DS_BLENDOPALPHA : -1;
}

// From src/Rendering/0x004F98B0_Graphics_ParseDeviceStateValue.cpp
// FUNCTION: 0x004F98B0
unsigned int __stdcall Graphics::ParseDeviceStateValue(void *value)
{
    ECBase::ECString *s = (ECBase::ECString *)value;
    if (*s == L"ZBUFFERENABLE_FALSE")
        return ZBUFFERENABLE_FALSE;
    if (*s == L"ZBUFFERENABLE_TRUE")
        return ZBUFFERENABLE_TRUE;
    if (*s == L"ZBUFFER_USEW")
        return ZBUFFER_USEW;
    if (*s == L"FILL_POINT")
        return FILL_POINT;
    if (*s == L"FILL_WIREFRAME")
        return FILL_WIREFRAME;
    if (*s == L"FILL_SOLID")
        return FILL_SOLID;
    if (*s == L"SHADE_FLAT")
        return SHADE_FLAT;
    if (*s == L"SHADE_GOURAUD")
        return SHADE_GOURAUD;
    if (*s == L"BLEND_ZERO")
        return BLEND_ZERO;
    if (*s == L"BLEND_ONE")
        return BLEND_ONE;
    if (*s == L"BLEND_SRCCOLOR")
        return BLEND_SRCCOLOR;
    if (*s == L"BLEND_INVSRCCOLOR")
        return BLEND_INVSRCCOLOR;
    if (*s == L"BLEND_SRCALPHA")
        return BLEND_SRCALPHA;
    if (*s == L"BLEND_INVSRCALPHA")
        return BLEND_INVSRCALPHA;
    if (*s == L"BLEND_DESTALPHA")
        return BLEND_DESTALPHA;
    if (*s == L"BLEND_INVDESTALPHA")
        return BLEND_INVDESTALPHA;
    if (*s == L"BLEND_DESTCOLOR")
        return BLEND_DESTCOLOR;
    if (*s == L"BLEND_INVDESTCOLOR")
        return BLEND_INVDESTCOLOR;
    if (*s == L"BLEND_SRCALPHASAT")
        return BLEND_SRCALPHASAT;
    if (*s == L"BLEND_BLENDFACTOR")
        return BLEND_BLENDFACTOR;
    if (*s == L"BLEND_INVBLENDFACTOR")
        return BLEND_INVBLENDFACTOR;
    if (*s == L"CULL_NONE")
        return CULL_NONE;
    if (*s == L"CULL_CW")
        return CULL_CW;
    if (*s == L"CULL_CCW")
        return CULL_CCW;
    if (*s == L"CMP_NEVER")
        return CMP_NEVER;
    if (*s == L"CMP_LESS")
        return CMP_LESS;
    if (*s == L"CMP_EQUAL")
        return CMP_EQUAL;
    if (*s == L"CMP_LESSEQUAL")
        return CMP_LESSEQUAL;
    if (*s == L"CMP_GREATER")
        return CMP_GREATER;
    if (*s == L"CMP_NOTEQUAL")
        return CMP_NOTEQUAL;
    if (*s == L"CMP_GREATEREQUAL")
        return CMP_GREATEREQUAL;
    if (*s == L"CMP_ALWAYS")
        return CMP_ALWAYS;
    if (*s == L"FOG_NONE")
        return FOG_NONE;
    if (*s == L"FOG_EXP")
        return FOG_EXP;
    if (*s == L"FOG_EXP2")
        return FOG_EXP2;
    if (*s == L"FOG_LINEAR")
        return FOG_LINEAR;
    if (*s == L"STENCILOP_KEEP")
        return STENCILOP_KEEP;
    if (*s == L"STENCILOP_ZERO")
        return STENCILOP_ZERO;
    if (*s == L"STENCILOP_REPLACE")
        return STENCILOP_REPLACE;
    if (*s == L"STENCILOP_INCRSAT")
        return STENCILOP_INCRSAT;
    if (*s == L"STENCILOP_DECRSAT")
        return STENCILOP_DECRSAT;
    if (*s == L"STENCILOP_INVERT")
        return STENCILOP_INVERT;
    if (*s == L"STENCILOP_INCR")
        return STENCILOP_INCR;
    if (*s == L"STENCILOP_DECR")
        return STENCILOP_DECR;
    if (*s == L"BLENDOP_ADD")
        return BLENDOP_ADD;
    if (*s == L"BLENDOP_SUBTRACT")
        return BLENDOP_SUBTRACT;
    if (*s == L"BLENDOP_REVSUBTRACT")
        return BLENDOP_REVSUBTRACT;
    if (*s == L"BLENDOP_MIN")
        return BLENDOP_MIN;
    if (*s == L"BLENDOP_MAX")
        return BLENDOP_MAX;
    if (*s == L"TRUE")
        return 1;
    if (*s == L"FALSE")
        return 0;
    int result = ((ECBase::ECString *)value)->WideToLong();
    if (result == 0)
    {
        float f = ((ECBase::ECString *)value)->WideToFloat();
        if (f != 0.0f)
            return *(unsigned int *)&f;
    }
    return result;
}

// From src/Rendering/0x004F9DE0_Graphics_ParseSamplerStateName.cpp
// FUNCTION: 0x004F9DE0
int __stdcall Graphics::ParseSamplerStateName(void *name)
{
    bool bVar1;

    bVar1 = ((ECBase::ECString *)name)->operator==((const wchar_t *)L"SAMP_ADDRESSU");
    if (bVar1)
    {
        return SAMP_ADDRESSU;
    }
    bVar1 = ((ECBase::ECString *)name)->operator==((const wchar_t *)L"SAMP_ADDRESSV");
    if (bVar1)
    {
        return SAMP_ADDRESSV;
    }
    bVar1 = ((ECBase::ECString *)name)->operator==((const wchar_t *)L"SAMP_ADDRESSW");
    if (bVar1)
    {
        return SAMP_ADDRESSW;
    }
    bVar1 = ((ECBase::ECString *)name)->operator==((const wchar_t *)L"SAMP_MAGFILTER");
    if (bVar1)
    {
        return SAMP_MAGFILTER;
    }
    bVar1 = ((ECBase::ECString *)name)->operator==((const wchar_t *)L"SAMP_MINFILTER");
    if (bVar1)
    {
        return SAMP_MINFILTER;
    }
    bVar1 = ((ECBase::ECString *)name)->operator==((const wchar_t *)L"SAMP_MIPFILTER");
    if (bVar1)
    {
        return SAMP_MIPFILTER;
    }
    bVar1 = ((ECBase::ECString *)name)->operator==((const wchar_t *)L"SAMP_MIPMAPLODBIAS");
    if (bVar1)
    {
        return SAMP_MIPMAPLODBIAS;
    }
    bVar1 = ((ECBase::ECString *)name)->operator==((const wchar_t *)L"SAMP_MAXMIPLEVEL");
    if (bVar1)
    {
        return SAMP_MAXMIPLEVEL;
    }
    bVar1 = ((ECBase::ECString *)name)->operator==((const wchar_t *)L"SAMP_MAXANISOTROPY");
    if (!bVar1)
    {
        bVar1 = ((ECBase::ECString *)name)->operator==((const wchar_t *)L"SAMP_SRGBTEXTURE");
        if (bVar1)
        {
            return SAMP_SRGBTEXTURE;
        }
        bVar1 = ((ECBase::ECString *)name)->operator==((const wchar_t *)L"SAMP_ELEMENTINDEX");
        if (bVar1)
        {
            return SAMP_ELEMENTINDEX;
        }
        bVar1 = ((ECBase::ECString *)name)->operator==((const wchar_t *)L"SAMP_BORDERCOLOR");
        if (bVar1)
        {
            return SAMP_BORDERCOLOR;
        }
    }
    return -1;
}

// From src/Rendering/0x004F9F10_Graphics_ParseSamplerStateValue.cpp
// FUNCTION: 0x004F9F10
unsigned int __stdcall Graphics::ParseSamplerStateValue(void *value)
{
    ECBase::ECString *s = (ECBase::ECString *)value;
    if (s->operator==((const wchar_t *)L"TEXADD_WRAP"))
        return TEXADD_WRAP;
    if (s->operator==((const wchar_t *)L"TEXADD_MIRROR"))
        return TEXADD_MIRROR;
    if (s->operator==((const wchar_t *)L"TEXADD_CLAMP"))
        return TEXADD_CLAMP;
    if (s->operator==((const wchar_t *)L"TEXADD_BORDER"))
        return TEXADD_BORDER;
    if (s->operator==((const wchar_t *)L"TEXADD_MIRRORONCE"))
        return TEXADD_MIRRORONCE;
    if (s->operator==((const wchar_t *)L"TEXFILT_NONE"))
        return TEXFILT_NONE;
    if (s->operator==((const wchar_t *)L"TEXFILT_POINT"))
        return TEXFILT_POINT;
    if (s->operator==((const wchar_t *)L"TEXFILT_LINEAR"))
        return TEXFILT_LINEAR;
    if (s->operator==((const wchar_t *)L"TEXFILT_ANISOTROPIC"))
        return TEXFILT_ANISOTROPIC;
    if (s->operator==((const wchar_t *)L"TEXFILT_PYRAMIDALQUAD"))
        return TEXFILT_PYRAMIDALQUAD;
    if (s->operator==((const wchar_t *)L"TEXFILT_GAUSSIANQUAD"))
        return TEXFILT_GAUSSIANQUAD;
    int result = ((ECBase::ECString *)value)->WideToLong();
    if (result == 0)
    {
        float f = ((ECBase::ECString *)value)->WideToFloat();
        if (f != 0.0f)
            return *(unsigned int *)&f;
    }
    return (unsigned int)result;
}

// From src/Rendering/0x004FD420_Graphics_SetForceSimplePixelShader.cpp
// FUNCTION: 0x004FD420
void Graphics::SetForceSimplePixelShader(bool enable)
{
    g_forceSimplePixelShader = enable;
}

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
void *Graphics::GetDirectDriver(void)
{
    return g_graphics->directDriver;
}

// From src/Rendering/0x005278C0_Graphics_GetCurrentDriver.cpp
// FUNCTION: 0x005278C0
void *__cdecl Graphics::GetCurrentDriver()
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

// From src/Rendering/0x005382E0_Graphics_CompareRenderablesByZDescending.cpp
// FUNCTION: 0x005382E0
bool __cdecl Graphics::CompareRenderablesByZDescending(void *a, void *b)
{
    Graphics::Vec3 pa;
    Graphics::Vec3 pb;
    Graphics::Vec3 *ra = ((Graphics::Renderable *)a)->GetPosition(&pa);
    Graphics::Vec3 *rb = ((Graphics::Renderable *)b)->GetPosition(&pb);
    if (ra->z > rb->z)
        return true;
    return false;
}

// From src/Rendering/0x005389B0_Graphics_SetFogOverride.cpp
// FUNCTION: 0x005389B0
void Graphics::SetFogOverride(const void *fog_or_null)
{
    if (fog_or_null == 0)
    {
        g_fogOverrideEnabled = false;
        return;
    }
    g_fogOverrideEnabled = true;
    g_fogOverrideColor = *(const __m128 *)fog_or_null;
    g_fogOverrideIntensity = ((const float *)fog_or_null)[4];
    g_fogOverrideCap = ((const float *)fog_or_null)[5];
    g_fogOverrideZenith = ((const float *)fog_or_null)[6];
}

// From src/Rendering/0x00572610_Graphics_SetMaterialGlobalFlag.cpp
// FUNCTION: 0x00572610
void __stdcall Graphics::SetMaterialGlobalFlag(int flag)
{
    SetMaterialGlobalFlag(static_cast<unsigned>(flag));
}

// The element, or s_default past the end: out of line in the exe for this
// element type, with Graphics' code.
// FUNCTION: 0x004F8DC0
template <> __declspec(noinline) void *ECBase::ECDynArray<Provider *>::At(unsigned int n)
{
    if (n < this->size())
        return &std::vector<Provider *>::operator[](n);
    return &s_default;
}
