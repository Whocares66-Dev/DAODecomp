// The original translation unit of the object 0x00461F40..0x00463280 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

// Scene headers supply their own VC8 container layouts.
#define DAO_VECTOR4F_OUT_OF_LINE_ASSIGNMENT
#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#include "Renderer/ObjectNodeLightReference.h"
#include "Renderer/LightManagerDefault.h"
#undef DAO_VECTOR4F_OUT_OF_LINE_ASSIGNMENT
#include "GraphicsStructures/ObjectNodePointLight.h"
#include "Math/Sphere.h"
#include "Math/Vector3f.h"

extern int g_graphicsDetailLevel;

namespace Renderer
{
class FocusObject
{
  public:
    int pad0[0x10];
    float x, y, z, w;
    int pad1[7];
    unsigned char flag;
};

} // namespace Renderer

struct SunVec4
{
    float x, y, z, w;
};

typedef char(__thiscall *Fn_bc)(void *self, float *a, float *b);

typedef void *(__thiscall *Fn_34)(void *self, void *out);

typedef void *(__thiscall *Fn_70)(void *self);

typedef void(__thiscall *Fn_74)(void *self, void *out);

#define MATH_POINTUA4F_ORIGIN_OUT_OF_LINE // HACK(0x004625D0)
#include "Math/PointUA4f.h"

namespace Math
{
namespace
{
namespace Vector4f
{
namespace UnitW
{
extern Math::Float4 s_vector;

extern unsigned s_guard;

} // namespace UnitW

} // namespace Vector4f

namespace SunVector = Vector4f;

} // namespace

} // namespace Math

namespace Renderer
{
class Renderable
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0c();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1c();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2c();
    virtual void vf30();
    virtual void vf34();
    virtual void *vf38();
    virtual void vf3c();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4c();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5c();
    virtual void vf60();
    virtual void vf64();
    virtual void *vf68();
    virtual int vf6c();
    virtual void vf70();
    virtual void vf74();
    virtual char vf78();
};

class Owner
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0c();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1c();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2c();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3c();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4c();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5c();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6c();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7c();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8c();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9c();
    virtual void vfa0();
    virtual unsigned vfa4();
    virtual void vfa8();
    virtual void vfac();
    virtual void vfb0();
    virtual void vfb4();
    virtual void vfb8();
    virtual void vfbc();
    virtual void vfc0();
    virtual void vfc4();
    virtual void vfc8();
    virtual void vfcc();
    virtual void vfd0();
    virtual void vfd4();
    virtual void vfd8();
    virtual void vfdc();
    virtual void vfe0();
    virtual void vfe4();
    virtual void vfe8();
    virtual void vfec();
    virtual void vff0();
    virtual void vff4();
    virtual void vff8();
    virtual void vffc();
    virtual void vf100();
    virtual void vf104();
    virtual void vf108();
    virtual void vf10c();
    virtual void vf110();
    virtual void vf114();
    virtual void vf118();
    virtual void vf11c();
    virtual void vf120();
    virtual void vf124();
    virtual void vf128();
    virtual void vf12c();
    virtual void vf130();
    virtual void vf134();
    virtual void vf138();
    virtual void vf13c();
    virtual void vf140();
    virtual void vf144();
    virtual void vf148();
    virtual void vf14c();
    virtual void vf150();
    virtual void vf154();
    virtual void vf158();
    virtual void vf15c();
    virtual void vf160();
    virtual void vf164();
    virtual void vf168();
    virtual void vf16c();
    virtual void vf170();
    virtual void vf174();
    virtual void vf178(bool *a, float *b);
};

} // namespace Renderer

// The aligned overload shares the executable body at 0x00451A30; its body here lets VC8 see it does not escape
// its arguments (ChooseForMoving shares the result's stack slot).
inline __declspec(noinline) Math::Vector4f *Vector3::Normalized(Math::Vector4f *__restrict out, const Math::Vector4f *v)
{
    float lenSq = v->x * v->x + v->y * v->y + v->z * v->z;
    if (lenSq <= 0.000001f)
    {
        Vector3 *u = Vector3::UnitX();
        out->x = u->x;
        out->y = u->y;
        out->z = u->z;
        return out;
    }
    float len = (float)sqrt((double)lenSq);
    float r = 1.0f / len;
    out->x = v->x * r;
    out->y = v->y * r;
    out->z = v->z * r;
    return out;
}

__forceinline Math::Vector4f SunDirection(float x, float y, float z)
{
    Math::Vector4f v;
    v.x = x;
    v.y = y;
    v.z = z;
    v.w = 1.0f;
    return v;
}


__declspec(align(16)) struct Aligned4f
{
    float v[4];
};

void Renderer::LightList::SetLimits(int count, bool (*score)(const void *, const void *))
{
    unk0[1] = count;
    unk0[0] = (int)score;
}

extern "C" void __cdecl _invalid_parameter_noinfo();

typedef ECBase::ECDynArray<GraphicsStructures::ILight *> LightVector;

typedef LightVector *(__thiscall *GetLightsFn)(void *);

typedef int(__thiscall *LightFn)(GraphicsStructures::ILight *);

__forceinline int LightType(GraphicsStructures::ILight *p)
{
    return ((LightFn *)(*(void ***)p))[4](p);
}

__forceinline int LightDomain(GraphicsStructures::ILight *p)
{
    return ((LightFn *)(*(void ***)p))[5](p);
}

#include "Math/Vector4f.h"
#include "Math/Float4.h"
#include <xmmintrin.h>
#include <math.h>
#include "Math/Point4f.h"
#include "Math/VectorUA4f.h"

namespace
{
class StaticVectorUA4f : public Math::VectorUA4f
{
  public:
    StaticVectorUA4f(const void *src) throw() : VectorUA4f(src)
    {
    }
    ~StaticVectorUA4f() throw()
    {
    }
};

} // namespace

#include "Renderer/LightList.h"
#include "Renderer/LightGroup.h"
#include "Renderer/LightSlot.h"
#include "Renderer/Renderer.h"
#include "GraphicsStructures/Object.h"
#include "GraphicsStructures/ObjectNodeLight.h"
#include "ECBase/ECStaticArray.h"

typedef General::SafePointer<Renderer::ObjectNodeLightReference> LightPointer;

namespace Renderer
{
template <class T> static __forceinline T &AtOrEmpty(std::vector<T> &v, unsigned index)
{
    if (index < size())
    {
        return v[index];
    }
    return VectorAtOrEmpty<T>::s_default;
}

typedef General::SafePointer<ObjectNodeLightReference> LightRef;

inline bool LightList::LightBefore::operator()(LightRef &left, LightRef &right) const
{
    return LightList::LightBefore(reinterpret_cast<GraphicsStructures::ObjectNodeLight *>(left.Get()->unk18),
                                  reinterpret_cast<GraphicsStructures::ObjectNodeLight *>(right.Get()->unk18));
}

} // namespace Renderer

static inline bool ContainsLightId(const ECBase::ECStaticArray<int> &subset, int id)
{
    unsigned total = subset.count;
    const int *ids = subset.data;
    for (unsigned i = 0; i < total; ++i)
    {
        int candidate = ids[i];
        if (candidate == id)
            return true;
        if (candidate > id)
            return false;
    }
    return false;
}

#include "Multithreading/Mutex.h"
#include "Graphics/GraphicsDriver.h"
#include "Renderer/SubmissionQueueNULL.h"
#include "Renderer/IUmbraRenderer.h"
#include "Renderer/EclipseUmbraServices.h"
#include "Renderer/EclipseToolsetUmbraServices.h"
#include "Umbra/Library.h"
#include "Graphics/RenderTarget.h"
#include "Graphics/Texture.h"
#include "General/SafePointer.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "FixedArray.h"
#include "VC8StringOperations.h"
#include "Renderer/FBVector4fResource.h"
#include "Renderer/FBFloat32Resource.h"
#include "Renderer/FBBackbufferResource.h"
#include "Renderer/FBEclipseResource.h"
#include "Renderer/FBTextureResource.h"
#include "Renderer/FBRenderTargetResource.h"
#include "Console/Console.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "Graphics/MaterialObjectInstance.h"
#include "Graphics/MaterialObjectManager.h"
#include "GraphicsStructures/Font.h"
#include "Renderer/MoviePlayerInternal.h"
#include "TexManager/TextureManager.h"
#include "EclipseGame.h"
#include "Renderer/ICameraInternal.h"
#include "Renderer/RenderContext.h"
#include "SpeedTree.h"
#include "Renderer/ShaderParameter.h"
#include "Graphics/MaterialManager.h"
#include "Physics/DebugLineBatch.h"
#include "Physics/PhysicsManager.h"
#include "CClientOptions.h"
#include "Graphics/GraphicsCapabilitiesDriver.h"
#include "Gff4/StructReader.h"
#include "Gff4/ListReader.h"
#include "Gff4/ValueRef.h"
#include "Renderer/FrameBufferEffect.h"
#include "Renderer/FrameBufferEffects.h"
#undef FindResource

namespace SpeedTree
{
void SetCameraAndLodFactor(Renderer::ICameraInternal *camera);

}

namespace Renderer
{
void ReleaseRenderTargets(unsigned char release);

ECBase::ECDynArray<ECBase::ECString> s_loadedFBEffectFileNames(0);

bool IsFBEffectFileLoaded(ECBase::ECString *name);

void *__cdecl CreateFrameBufferResource(const wchar_t *name, int kind);

class ObjectNodeLightReference;

void *__cdecl GetViewState();

} // namespace Renderer

namespace Graphics
{
class MaterialPass;

}

extern Graphics::MaterialPass *g_lastAppliedMaterialPass;

unsigned char g_rendererSceneEnabled = 1;

extern unsigned int g_multisampleRequest;

extern unsigned int g_multisampleLimit;

static __forceinline Graphics::RenderTarget **BoundSlot(unsigned i)
{
    if (!(i < Renderer::s_boundTargets.Size()))
    {
        return &FixedArray<Graphics::RenderTarget *>::s_default;
    }
    return reinterpret_cast<Graphics::RenderTarget **>(Renderer::s_boundTargets.Data()) + i;
}

static __forceinline void InitializeClearColor(Renderer::ClearColor &color)
{
    color.r = 0.0f;
    color.g = 0.0f;
    color.b = 0.0f;
    color.a = 1.0f;
}

extern CClientOptions *g_ClientOptions;

extern bool g_lowEndHardwareMode;

void SetGraphicsDetailLevel(int level);

namespace Renderer
{
void SetLowEndHardwareMode(bool lowEnd);

}

unsigned char g_textureManagerCreated;

int g_textureQuality = 1;

namespace Renderer
{
FrameBufferEffect *FindFrameBufferEffect(const ECBase::ECString &name);

void QueueFBEffectRequest(FrameBufferEffect *owner, const ECBase::ECString &file, const ECBase::ECString &effect);

void ProcessFBEffectRequests();

void SetDepthPassColorWrite(unsigned char enable);

void SelectDepthPath();

} // namespace Renderer

extern Renderer::RenderContext g_viewState;

bool g_umbraInitialized;

bool g_umbraDrawDisabled;

Renderer::IUmbraRenderer *g_pUmbraRenderer;

Renderer::EclipseUmbraServices *g_umbraServices;

namespace Renderer
{
SubmissionQueueNULL *g_umbraSubmissionQueue;

bool g_umbraSkippedForMultiGpu;

void InitUmbra(bool toolset);

void ShutdownUmbra();

typedef General::SafePointer<ObjectNodeLightReference> LightReference;

} // namespace Renderer

#include "Eclipse/IGraphicsInternal.h"
#include <vector>

namespace Renderer
{
struct LightSlotLess
{
    bool operator()(LightSlot *left, LightSlot *right) const
    {
        return LightList::LightBefore(reinterpret_cast<void *>(left->light.Get()->unk18),
                                      reinterpret_cast<void *>(right->light.Get()->unk18));
    }
};

} // namespace Renderer

extern "C" void __cdecl _invalid_parameter_noinfo(void);

extern Eclipse::IGraphicsInternal *g_graphics;

extern Renderer::LightSlot *DAT_00C1EF24;

// From src/Rendering/0x00461F40_Renderer_LightManagerDefault_MarkChanged.cpp
// FUNCTION: 0x00461F40
void Renderer::LightManagerDefault::MarkChanged()
{
    unsigned v = (unsigned)lightsStamp;
    if (v < 0xFFFFFFFFu)
    {
        lightsStamp = (int)(v + 1);
    }
    else
    {
        lightsStamp = 1;
    }
}

// From
// src/Rendering/0x00461F60_Renderer_LightManagerDefault_MarkLayoutChanged.cpp
// FUNCTION: 0x00461F60
void Renderer::LightManagerDefault::MarkLayoutChanged()
{
    int v = layoutStamp + 1;
    if (v == -1)
    {
        v = 1;
    }
    layoutStamp = v;
}

// From src/Rendering/0x00461F80_Renderer_LightManagerDefault_NextFrame.cpp
// FUNCTION: 0x00461F80
void Renderer::LightManagerDefault::NextFrame()
{
    int s = frameStamp + 1;
    if (s == -1)
    {
        s = 1;
    }
    frameStamp = s;
}

// Emit the header's inline assignment COMDAT without retaining the pointer at
// link time.
// FUNCTION: 0x00461FA0 Math::Vector4f::operator=
extern __declspec(selectany) Math::Vector4f &(Math::Vector4f::*const g_vector4fAssignment)(const Math::Vector4f &) =
    &Math::Vector4f::operator=;

// From src/Core/0x00461FD0_Math_Vector4f_UnitW.cpp
// FUNCTION: 0x00461FD0
const Math::Vector4f *__cdecl Math::Vector4f::UnitW()
{
    static Math::Vector4f s_vector(0.0f, 0.0f, 0.0f, 1.0f);
    return &s_vector;
}

// From src/Core/0x00462010_Math_Vector4f_ScaledXYZ.cpp
// FUNCTION: 0x00462010
float *__cdecl Math::Vector4f::ScaledXYZ(float *out, const float *v, float s)
{
    out[0] = v[0];
    out[1] = v[1];
    out[2] = v[2];
    out[3] = v[3];
    __declspec(align(16)) float t[4];
    t[0] = s;
    t[1] = s;
    t[2] = s;
    t[3] = 1.0f;
    *(__m128 *)out = _mm_mul_ps(*(__m128 *)out, *(__m128 *)t);
    return out;
}

// From src/Core/0x00462060_Math_Vector4f_NormalizedXYZ.cpp
// FUNCTION: 0x00462060
float *__cdecl Math::Vector4f::NormalizedXYZ(float *out, const float *v)
{
    Math::Vector4f local(v[0], v[1], v[2], v[3]);
    local.NormalizeW();
    float d = Dot4(local, local);
    if (d <= 1e-06f)
    {
        static int s_guard;
        static float s_unitX;
        static float s_unitY;
        static float s_unitZ;
        static float s_unitW;
        if ((s_guard & 1) == 0)
        {
            s_guard |= 1;
            s_unitX = 1.0f;
            s_unitY = 0.0f;
            s_unitZ = 0.0f;
            s_unitW = 0.0f;
        }
        out[0] = s_unitX;
        out[1] = s_unitY;
        out[2] = s_unitZ;
        out[3] = s_unitW;
        return out;
    }
    float inv = 1.0f / sqrtf(d);
    out[0] = local.x;
    out[1] = local.y;
    out[2] = local.z;
    out[3] = local.w;
    __m128 a = *(__m128 *)out;
    local.x = inv;
    local.y = inv;
    local.z = inv;
    local.w = 1.0f;
    __m128 b = *(__m128 *)&local.x;
    *(__m128 *)out = _mm_mul_ps(a, b);
    return out;
}

// Array construction emits the out-of-line default constructor used by the
// executable.
// FUNCTION: 0x00462180 Math::Point4f::Point4f
Math::Point4f *NewPoint4fArray(unsigned int count)
{
    return new Math::Point4f[count];
}

// From src/Core/VectorUA4f.cpp
// FUNCTION: 0x004621A0
Math::VectorUA4f::VectorUA4f(const VectorUA4f &o)
{
    x = o.x;
    y = o.y;
    z = o.z;
    w = o.w;
}

// FUNCTION: 0x004621D0
bool __cdecl Renderer::LightList::ScoreGreater(const void *a, const void *b)
{
    const ObjectNodeLightReference *first = static_cast<LightPointer *>(const_cast<void *>(a))->Get();
    double score = reinterpret_cast<const GraphicsStructures::ObjectNodeLight *>(first->unk18)->score;
    const ObjectNodeLightReference *second = static_cast<LightPointer *>(const_cast<void *>(b))->Get();
    if (reinterpret_cast<const GraphicsStructures::ObjectNodeLight *>(second->unk18)->score < score)
        return true;
    return false;
}

// From src/Rendering/0x00462210_Renderer_LightManagerDefault_ApplyQuality.cpp
// FUNCTION: 0x00462210
void Renderer::LightManagerDefault::ApplyQuality()
{
    int hi = 2;
    int lo = 3;
    if (g_graphicsDetailLevel == 0)
    {
        hi = 0;
        lo = 1;
    }
    levelDynamic.SetLimits(hi, LightList::ScoreGreater);
    levelStatic.SetLimits(lo, LightList::ScoreGreater);
    figureStatic.SetLimits(lo, LightList::ScoreGreater);
    figureDynamic.SetLimits(hi, LightList::ScoreGreater);
    probes.SetLimits(1, LightList::ScoreGreater);
    ambient.SetLimits(1, LightList::ScoreGreater);
}

// From
// src/Rendering/0x00462290_Renderer_LightManagerDefault_GetShadowDirection.cpp
// FUNCTION: 0x00462290
bool Renderer::LightManagerDefault::GetShadowDirection(float *out)
{
    unsigned *o = (unsigned *)out;
    unsigned ax = *(unsigned *)&shadowDirection.x;
    o[0] = ax;
    unsigned ay = *(unsigned *)&shadowDirection.y;
    o[1] = ay;
    unsigned az = *(unsigned *)&shadowDirection.z;
    out[3] = 1.0f;
    o[2] = az;
    return true;
}

// From src/Rendering/0x004622C0_Renderer_LightManagerDefault_LightSubsetOf.cpp
// FUNCTION: 0x004622C0
void *Renderer::LightManagerDefault::LightSubsetOf(void *renderable)
{
    if (useLightSubsets)
    {
        LightSubsetLayout *l = layout;
        int id = ((int *)renderable)[10];
        if (l != 0 && id != -1)
        {
            return l->subsets + id * 2;
        }
    }
    return 0;
}

namespace Renderer
{
// FUNCTION: 0x004622F0 Renderer::VectorAtOrEmpty::AtOrEmpty
template <> LightReference *VectorAtOrEmpty<LightReference>::AtOrEmpty(unsigned int index)
{
    if (index < size())
    {
        return &(*this)[index];
    }
    return &VectorAtOrEmpty<LightReference>::s_default;
}

} // namespace Renderer

#include <windows.h>
// Keep the request header's original string layout isolated from the STL.
#include <Renderer/FBEffectRequest.h>

template <class T> static __forceinline void AddUnique(ECBase::ECDynArray<T> *entries, const T &value)
{
    if (entries->IndexOf(value) == -1)
        entries->push_back(value);
}

namespace Renderer
{
void __cdecl ApplyFBEffectRequestToLoaded(FBEffectRequest *request);

void __cdecl MergeLoadedFBEffects(FBEffectRequest *request, ECBase::ECDynArray<FrameBufferEffect *> *effects);

static __forceinline const ShaderParameter &ScreenshotAt(const ShaderParameterList &queue, unsigned index)
{
    if (index < queue.size())
        return queue[index];
    return VectorAtOrEmpty<ShaderParameter>::s_default;
}

static __forceinline void SaveRenderTarget(Renderer *renderer, Graphics::GraphicsDriver *driver, unsigned i,
                                           const ECBase::ECString &name)
{
    driver->SaveToFileOther(renderer->GetRenderTarget(), name, ScreenshotAt(renderer->vec2C, i).imageFormat,
                            ScreenshotAt(renderer->vec2C, i).crop, ScreenshotAt(renderer->vec2C, i).imageInfo);
}

} // namespace Renderer

ECBase::ECString Renderer::Renderer::s_physicsMaterialName(L"Physics.mao");

ECBase::ECString Renderer::Renderer::s_physicsSemanticName(L"Default");

// FUNCTION: 0x00462320
Renderer::LightSlot *Renderer::LightGroup::SlotAt(unsigned int index)
{
    LightSlot **slot;
    if (index < slots.InlineSize())
        slot = &slots.ElementAt(index);
    else
        slot = &DAT_00C1EF24;
    return *slot;
}

// From src/Rendering/0x00462360_Renderer_LightManagerDefault_PrepareFrame.cpp
// FUNCTION: 0x00462360
void Renderer::LightManagerDefault::PrepareFrame()
{
    NextFrame();
    Graphics::ISceneInstance *s = ISceneSubManager_data.scene;
    LightSubsetLayout *lay = (LightSubsetLayout *)s->layout;
    layout = lay;
    if (lay != 0)
    {
        if (lay->type == 1)
        {
            *(__m128 *)&shadowDirection = *(__m128 *)&lay->sunDir;
            return;
        }
        if (lay->type == 2)
        {
            FocusObject *f = (FocusObject *)s->focusObject;
            if (f != 0 && f->flag != 0)
            {
                Math::Vector4f pos;
                Math::Vector4f focus;
                focus.x = f->x;
                focus.y = f->y;
                focus.z = f->z;
                focus.w = f->w;
                pos.x = 0.0;
                pos.y = 0.0;
                pos.z = 0.0;
                if (focus.w == 1.0f)
                {
                    s->GetPlayerPosition(&pos);
                    Math::Vector4f hp;
                    hp.x = pos.x;
                    hp.y = pos.y;
                    hp.z = pos.z;
                    hp.w = 1.0f;
                    Math::Vector4f d;
                    Math::Vector4f n;
                    shadowDirection.NormalizedW((float *)Math::Vector4f::NormalizedXYZ(
                        (float *)&n, (float *)Math::Vector4f::SubHomogeneous(&d, &hp, &focus)));
                    return;
                }
                shadowDirection.NormalizedW(&focus.x);
            }
        }
    }
}

// From src/Rendering/0x00462470_Renderer_LightManagerDefault_SetSunOf.cpp
// FUNCTION: 0x00462470
void Renderer::LightManagerDefault::SetSunOf(void *state, void *subset, float *direction, float *colour, bool atOnce)
{
    float k = 1.0f;
    if (subset != 0 && sunOccludable && (((int *)subset)[1] == 0 || **(int **)subset != -1))
    {
        k = 0.1f;
    }
    ::Renderer::LightState *s = (::Renderer::LightState *)state;
    s->EaseSun(k, atOnce);
    k = s->sunShare;
    SunVec4 v;
    v = *(SunVec4 *)colour;
    v.x = v.x * k;
    v.y = v.y * k;
    v.z = v.z * k;
    s->SetSun(direction, &v.x);
}

// From src/Rendering/0x00462520_Renderer_LightManagerDefault_BoundsOf.cpp
// FUNCTION: 0x00462520
void Renderer::LightManagerDefault::BoundsOf(void *owner, void *renderable, void *state, float *outCentre,
                                             float *outRadius)
{
    float unk0 = 0.0f;
    float r = 0.0f;
    Math::Vector4f c;
    Math::Vector4f tmp;
    c.x = 0.0f;
    c.y = 0.0f;
    c.z = 0.0f;
    if (((LightStateOwner *)state)->useOwnerBounds != 0)
    {
        if (!((Fn_bc)(*(void ***)owner)[0x2f])(owner, &c.x, &r))
        {
            void *src = ((Fn_34)(*(void ***)owner)[0x0d])(owner, &tmp);
            ((Math::Vector4f *)&c.x)->NormalizedW((float *)src);
        }
    }
    else
    {
        Math::Sphere *p = (Math::Sphere *)((Fn_70)(*(void ***)renderable)[0x1c])(renderable);
        if (p != 0)
        {
            c.v = p->center.v;
            r = p->radius;
        }
        else
        {
            ((Fn_74)(*(void ***)renderable)[0x1d])(renderable, &c);
        }
    }
    *(__m128 *)outCentre = *(__m128 *)&c;
    *outRadius = r;
}

// From src/Rendering/0x004625D0_Renderer_LightManagerDefault_GetSun.cpp
// FUNCTION: 0x004625D0
bool Renderer::LightManagerDefault::GetSun(float *outDirection, float *outLevelColour, float *outFigureColour,
                                           unsigned char *outOccludable)
{
    bool result = false;
    LightSubsetLayout *layout = static_cast<LightSubsetLayout *>(ISceneSubManager_data.scene->layout);
    if (layout != 0)
    {
        if (layout->mode == 1)
        {
            unsigned *d = (unsigned *)outDirection;
            d[0] = layout->direction[0];
            d[1] = layout->direction[1];
            unsigned d2 = layout->direction[2];
            outDirection[3] = 1.0f;
            d[2] = d2;
            unsigned *lc = (unsigned *)outLevelColour;
            lc[0] = layout->levelColour[0];
            lc[1] = layout->levelColour[1];
            lc[2] = layout->levelColour[2];
            lc[3] = layout->levelColour[3];
            unsigned *fc = (unsigned *)outFigureColour;
            fc[0] = layout->figureColour[0];
            fc[1] = layout->figureColour[1];
            fc[2] = layout->figureColour[2];
            fc[3] = layout->figureColour[3];
            *outOccludable = layout->occludable;
            result = true;
        }
        else if (layout->mode == 2)
        {
            unsigned *d = (unsigned *)outDirection;
            d[0] = *(unsigned *)&shadowDirection.x;
            d[1] = *(unsigned *)&shadowDirection.y;
            unsigned d2 = *(unsigned *)&shadowDirection.z;
            outDirection[3] = 1.0f;
            d[2] = d2;
            *(Math::Float4 *)outLevelColour = *(Math::Float4 *)&Math::PointUA4f::GetOrigin();
            *(Math::Float4 *)outFigureColour = *(Math::Float4 *)&Math::PointUA4f::GetOrigin();
            *outOccludable = 0;
            result = true;
        }
    }
    if (!result)
    {
        if ((Math::SunVector::UnitW::s_guard & 1) == 0)
        {
            Math::SunVector::UnitW::s_guard = Math::SunVector::UnitW::s_guard | 1;
            Math::SunVector::UnitW::s_vector.x = 0.0f;
            Math::SunVector::UnitW::s_vector.y = 0.0f;
            Math::SunVector::UnitW::s_vector.z = 0.0f;
            Math::SunVector::UnitW::s_vector.w = 1.0f;
        }
        if (outDirection != &Math::SunVector::UnitW::s_vector.x)
        {
            *(Math::Float4 *)outDirection = Math::SunVector::UnitW::s_vector;
        }
        *(Math::Float4 *)outFigureColour = *(Math::Float4 *)&Math::PointUA4f::GetOrigin();
        *(Math::Float4 *)outLevelColour = *(Math::Float4 *)outFigureColour;
        *outOccludable = 0;
    }
    return result;
}

// FUNCTION: 0x00462790
void Renderer::LightList::RefreshBrightness()
{
    int count = references.InlineSize();
    int i = 0;
    if (count > 0)
    {
        do
        {
            LightPointer &entry = AtOrEmpty(references, i);
            if (entry.Get()->unk18)
                reinterpret_cast<GraphicsStructures::ObjectNodeLight *>(entry.Get()->unk18)->RefreshBrightness();
            ++i;
        } while (i < count);
    }
}

// From src/Rendering/0x00462800_Renderer_LightManagerDefault_BeginUpdate.cpp
// FUNCTION: 0x00462800
void Renderer::LightManagerDefault::BeginUpdate(void *unused1, void *unused2)
{
    GetSun(&sunDirection.x, &sunColorLevel.x, &sunColorFigures.x, (unsigned char *)&sunOccludable);
    levelDynamic.RefreshBrightness();
    levelStatic.RefreshBrightness();
}

int Renderer::LightManagerDefault::pointLights;

int Renderer::LightManagerDefault::pointLightsOther;

int Renderer::LightManagerDefault::lightsOfType2;

int Renderer::LightManagerDefault::lightsOfType3;
