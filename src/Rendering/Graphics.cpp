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

// From src/Rendering/0x004F93B0_Graphics_ParseDeviceStateName.cpp
// FUNCTION: 0x004F93B0
int __stdcall Graphics::ParseDeviceStateName(ECBase::ECString *name)
{
    if (*name == L"DS_ZENABLE")
        return 0;
    if (*name == L"DS_FILLMODE")
        return 1;
    if (*name == L"DS_SHADEMODE")
        return 2;
    if (*name == L"DS_ZWRITEENABLE")
        return 3;
    if (*name == L"DS_ALPHATESTENABLE")
        return 4;
    if (*name == L"DS_SRCBLEND")
        return 5;
    if (*name == L"DS_DESTBLEND")
        return 6;
    if (*name == L"DS_CULLMODE")
        return 7;
    if (*name == L"DS_ZFUNC")
        return 8;
    if (*name == L"DS_ALPHAREF")
        return 9;
    if (*name == L"DS_ALPHAFUNC")
        return 10;
    if (*name == L"DS_ALPHABLENDENABLE")
        return 11;
    if (*name == L"DS_FOGENABLE")
        return 12;
    if (*name == L"DS_FOGCOLOR")
        return 13;
    if (*name == L"DS_FOGTABLEMODE")
        return 14;
    if (*name == L"DS_FOGSTART")
        return 15;
    if (*name == L"DS_FOGEND")
        return 16;
    if (*name == L"DS_FOGDENSITY")
        return 17;
    if (*name == L"DS_RANGEFOGENABLE")
        return 18;
    if (*name == L"DS_STENCILENABLE")
        return 19;
    if (*name == L"DS_STENCILFAIL")
        return 20;
    if (*name == L"DS_STENCILZFAIL")
        return 21;
    if (*name == L"DS_STENCILPASS")
        return 22;
    if (*name == L"DS_STENCILFUNC")
        return 23;
    if (*name == L"DS_STENCILREF")
        return 24;
    if (*name == L"DS_STENCILMASK")
        return 25;
    if (*name == L"DS_STENCILWRITEMASK")
        return 26;
    if (*name == L"DS_CLIPPING")
        return 27;
    if (*name == L"DS_FOGVERTEXMODE")
        return 28;
    if (*name == L"DS_CLIPPLANEENABLE")
        return 29;
    if (*name == L"DS_MULTISAMPLEANTIALIAS")
        return 30;
    if (*name == L"DS_MULTISAMPLEMASK")
        return 31;
    if (*name == L"DS_COLORWRITEMASK")
        return 32;
    if (*name == L"DS_BLENDOP")
        return 33;
    if (*name == L"DS_SCISSORTESTENABLE")
        return 34;
    if (*name == L"DS_SLOPESCALEDEPTHBIAS")
        return 35;
    if (*name == L"DS_TWOSIDEDSTENCILMODE")
        return 36;
    if (*name == L"DS_CCW_STENCILFAIL")
        return 37;
    if (*name == L"DS_CCW_STENCILZFAIL")
        return 38;
    if (*name == L"DS_CCW_STENCILPASS")
        return 39;
    if (*name == L"DS_CCW_STENCILFUNC")
        return 40;
    if (*name == L"DS_COLORWRITEMASK1")
        return 41;
    if (*name == L"DS_COLORWRITEMASK2")
        return 42;
    if (*name == L"DS_COLORWRITEMASK3")
        return 43;
    if (*name == L"DS_BLENDFACTOR")
        return 44;
    if (*name == L"DS_SRGBWRITEENABLE")
        return 45;
    if (*name == L"DS_DEPTHBIAS")
        return 46;
    if (*name == L"DS_SEPARATEALPHABLENDENABLE")
        return 47;
    if (*name == L"DS_SRCBLENDALPHA")
        return 48;
    if (*name == L"DS_DESTBLENDALPHA")
        return 49;
    return (*name == L"DS_BLENDOPALPHA") ? 50 : -1;
}

// From src/Rendering/0x004F98B0_Graphics_ParseDeviceStateValue.cpp
// FUNCTION: 0x004F98B0
unsigned int __stdcall Graphics::ParseDeviceStateValue(void *value)
{
    ECBase::ECString *s = (ECBase::ECString *)value;
    if (*s == L"ZBUFFERENABLE_FALSE")
        return 0;
    if (*s == L"ZBUFFERENABLE_TRUE")
        return 1;
    if (*s == L"ZBUFFER_USEW")
        return 2;
    if (*s == L"FILL_POINT")
        return 3;
    if (*s == L"FILL_WIREFRAME")
        return 4;
    if (*s == L"FILL_SOLID")
        return 5;
    if (*s == L"SHADE_FLAT")
        return 6;
    if (*s == L"SHADE_GOURAUD")
        return 7;
    if (*s == L"BLEND_ZERO")
        return 8;
    if (*s == L"BLEND_ONE")
        return 9;
    if (*s == L"BLEND_SRCCOLOR")
        return 10;
    if (*s == L"BLEND_INVSRCCOLOR")
        return 11;
    if (*s == L"BLEND_SRCALPHA")
        return 12;
    if (*s == L"BLEND_INVSRCALPHA")
        return 13;
    if (*s == L"BLEND_DESTALPHA")
        return 14;
    if (*s == L"BLEND_INVDESTALPHA")
        return 15;
    if (*s == L"BLEND_DESTCOLOR")
        return 16;
    if (*s == L"BLEND_INVDESTCOLOR")
        return 17;
    if (*s == L"BLEND_SRCALPHASAT")
        return 18;
    if (*s == L"BLEND_BLENDFACTOR")
        return 21;
    if (*s == L"BLEND_INVBLENDFACTOR")
        return 22;
    if (*s == L"CULL_NONE")
        return 23;
    if (*s == L"CULL_CW")
        return 24;
    if (*s == L"CULL_CCW")
        return 25;
    if (*s == L"CMP_NEVER")
        return 26;
    if (*s == L"CMP_LESS")
        return 27;
    if (*s == L"CMP_EQUAL")
        return 28;
    if (*s == L"CMP_LESSEQUAL")
        return 29;
    if (*s == L"CMP_GREATER")
        return 30;
    if (*s == L"CMP_NOTEQUAL")
        return 31;
    if (*s == L"CMP_GREATEREQUAL")
        return 32;
    if (*s == L"CMP_ALWAYS")
        return 33;
    if (*s == L"FOG_NONE")
        return 34;
    if (*s == L"FOG_EXP")
        return 35;
    if (*s == L"FOG_EXP2")
        return 36;
    if (*s == L"FOG_LINEAR")
        return 37;
    if (*s == L"STENCILOP_KEEP")
        return 38;
    if (*s == L"STENCILOP_ZERO")
        return 39;
    if (*s == L"STENCILOP_REPLACE")
        return 40;
    if (*s == L"STENCILOP_INCRSAT")
        return 41;
    if (*s == L"STENCILOP_DECRSAT")
        return 42;
    if (*s == L"STENCILOP_INVERT")
        return 43;
    if (*s == L"STENCILOP_INCR")
        return 44;
    if (*s == L"STENCILOP_DECR")
        return 45;
    if (*s == L"BLENDOP_ADD")
        return 46;
    if (*s == L"BLENDOP_SUBTRACT")
        return 47;
    if (*s == L"BLENDOP_REVSUBTRACT")
        return 48;
    if (*s == L"BLENDOP_MIN")
        return 49;
    if (*s == L"BLENDOP_MAX")
        return 50;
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
        return 0;
    }
    bVar1 = ((ECBase::ECString *)name)->operator==((const wchar_t *)L"SAMP_ADDRESSV");
    if (bVar1)
    {
        return 1;
    }
    bVar1 = ((ECBase::ECString *)name)->operator==((const wchar_t *)L"SAMP_ADDRESSW");
    if (bVar1)
    {
        return 2;
    }
    bVar1 = ((ECBase::ECString *)name)->operator==((const wchar_t *)L"SAMP_MAGFILTER");
    if (bVar1)
    {
        return 3;
    }
    bVar1 = ((ECBase::ECString *)name)->operator==((const wchar_t *)L"SAMP_MINFILTER");
    if (bVar1)
    {
        return 4;
    }
    bVar1 = ((ECBase::ECString *)name)->operator==((const wchar_t *)L"SAMP_MIPFILTER");
    if (bVar1)
    {
        return 5;
    }
    bVar1 = ((ECBase::ECString *)name)->operator==((const wchar_t *)L"SAMP_MIPMAPLODBIAS");
    if (bVar1)
    {
        return 6;
    }
    bVar1 = ((ECBase::ECString *)name)->operator==((const wchar_t *)L"SAMP_MAXMIPLEVEL");
    if (bVar1)
    {
        return 7;
    }
    bVar1 = ((ECBase::ECString *)name)->operator==((const wchar_t *)L"SAMP_MAXANISOTROPY");
    if (!bVar1)
    {
        bVar1 = ((ECBase::ECString *)name)->operator==((const wchar_t *)L"SAMP_SRGBTEXTURE");
        if (bVar1)
        {
            return 9;
        }
        bVar1 = ((ECBase::ECString *)name)->operator==((const wchar_t *)L"SAMP_ELEMENTINDEX");
        if (bVar1)
        {
            return 10;
        }
        bVar1 = ((ECBase::ECString *)name)->operator==((const wchar_t *)L"SAMP_BORDERCOLOR");
        if (bVar1)
        {
            return 0xb;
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
        return 0;
    if (s->operator==((const wchar_t *)L"TEXADD_MIRROR"))
        return 1;
    if (s->operator==((const wchar_t *)L"TEXADD_CLAMP"))
        return 2;
    if (s->operator==((const wchar_t *)L"TEXADD_BORDER"))
        return 3;
    if (s->operator==((const wchar_t *)L"TEXADD_MIRRORONCE"))
        return 4;
    if (s->operator==((const wchar_t *)L"TEXFILT_NONE"))
        return 5;
    if (s->operator==((const wchar_t *)L"TEXFILT_POINT"))
        return 6;
    if (s->operator==((const wchar_t *)L"TEXFILT_LINEAR"))
        return 7;
    if (s->operator==((const wchar_t *)L"TEXFILT_ANISOTROPIC"))
        return 8;
    if (s->operator==((const wchar_t *)L"TEXFILT_PYRAMIDALQUAD"))
        return 9;
    if (s->operator==((const wchar_t *)L"TEXFILT_GAUSSIANQUAD"))
        return 10;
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
