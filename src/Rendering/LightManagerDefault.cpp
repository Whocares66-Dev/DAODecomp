#include "Renderer/ObjectNodeLightReference.h"

// Scene headers supply their own VC8 container layouts.
#define DAO_VECTOR4F_OUT_OF_LINE_ASSIGNMENT
#include "Renderer/LightManagerDefault.h"
#undef DAO_VECTOR4F_OUT_OF_LINE_ASSIGNMENT
#include "GraphicsStructures/ObjectNodePointLight.h"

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

namespace Math
{
namespace PointUA4f
{
void *GetOrigin();
}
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
} // namespace Renderer

namespace Renderer
{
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

namespace
{
struct Vec3f
{
    float x, y, z;
};
struct __declspec(align(16)) Vector3
{
    float x, y, z;
    static __forceinline float *UnitX();
    static Vector3 *Normalized(Vector3 *, const Vector3 *);
    struct UnitZ
    {
        static unsigned s_guard;
        static Vec3f s_vector;
    };
};
typedef Vector3 MovingVector3;
} // namespace

namespace Renderer
{
template <class T> T *__fastcall VectorAtOrEmpty(void *, float *, unsigned);
}

namespace
{
__forceinline float *Vector3::UnitX()
{
    static Vector3 s_vector;
    static unsigned s_guard;
    if ((s_guard & 1) == 0)
    {
        s_guard = s_guard | 1;
        s_vector.x = 1.0f;
        s_vector.y = 0.0f;
        s_vector.z = 0.0f;
    }
    return &s_vector.x;
}

Vector3 *Vector3::Normalized(Vector3 *__restrict out, const Vector3 *v)
{
    float lenSq = v->x * v->x + v->y * v->y + v->z * v->z;
    if (lenSq <= 0.000001f)
    {
        float *u = Vector3::UnitX();
        out->x = u[0];
        out->y = u[1];
        out->z = u[2];
        return out;
    }
    float len = (float)sqrt((double)lenSq);
    float r = 1.0f / len;
    out->x = v->x * r;
    out->y = v->y * r;
    out->z = v->z * r;
    return out;
}

} // namespace
__forceinline Math::Vector4f SunDirection(float x, float y, float z)
{
    Math::Vector4f v;
    v.x = x;
    v.y = y;
    v.z = z;
    v.w = 1.0f;
    return v;
}

namespace
{
namespace Quaternion
{
float *FromDirectionZUp(float *, float *);
}
namespace SunQuaternion = Quaternion;
} // namespace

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
    Renderer::LightState *s = (Renderer::LightState *)state;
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
        void *p = ((Fn_70)(*(void ***)renderable)[0x1c])(renderable);
        if (p != 0)
        {
            *(__m128 *)&c = *(__m128 *)((char *)p + 0x10);
            r = *(float *)((char *)p + 0x20);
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
            *(Math::Float4 *)outLevelColour = *(Math::Float4 *)Math::PointUA4f::GetOrigin();
            *(Math::Float4 *)outFigureColour = *(Math::Float4 *)Math::PointUA4f::GetOrigin();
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
        *(Math::Float4 *)outFigureColour = *(Math::Float4 *)Math::PointUA4f::GetOrigin();
        *(Math::Float4 *)outLevelColour = *(Math::Float4 *)outFigureColour;
        *outOccludable = 0;
    }
    return result;
}

// From src/Rendering/0x00462800_Renderer_LightManagerDefault_BeginUpdate.cpp
// FUNCTION: 0x00462800
void Renderer::LightManagerDefault::BeginUpdate(void *unused1, void *unused2)
{
    GetSun(&sunDirection.x, &sunColorLevel.x, &sunColorFigures.x, (unsigned char *)&sunOccludable);
    levelDynamic.RefreshBrightness();
    levelStatic.RefreshBrightness();
}

// From
// src/Rendering/0x004632F0_Renderer_LightManagerDefault_LightManagerDefault.cpp
// FUNCTION: 0x004632F0
Renderer::LightManagerDefault::~LightManagerDefault()
{
}

// From src/Rendering/0x00464200_Renderer_LightManagerDefault_ChooseForPoint.cpp
// FUNCTION: 0x00464200
void Renderer::LightManagerDefault::ChooseForPoint(float *place, float radius, void *state, unsigned char mask)
{
    if (mask & 1)
    {
        levelDynamic.ChooseFor(place, radius, state, 0, 1, -1, -1, 0xff, 0);
    }
    if (mask & 2)
    {
        ambient.ChooseFor(place, radius, (char *)state + 0x30, 0, 0, -1, -1, 0xff, 0);
    }
    if (mask & 4)
    {
        levelStatic.ChooseFor(place, radius, (char *)state + 0x10, 0, 0, -1, -1, 0xff, 0);
    }
    if (mask & 8)
    {
        probes.ChooseFor(place, radius, (char *)state + 0x20, 0, 0, -1, -1, 0xff, 0);
    }
    if (mask & 0x10)
    {
        figureStatic.ChooseFor(place, radius, (char *)state + 0x10, 0, 0, -1, -1, 0xff, 0);
    }
    if (mask & 0x20)
    {
        figureDynamic.ChooseFor(place, radius, state, 0, 0, -1, -1, 0xff, 0);
    }
}

// From src/Rendering/0x00464310_Renderer_LightManagerDefault_ChooseForLevel.cpp
// FUNCTION: 0x00464310
void Renderer::LightManagerDefault::ChooseForLevel(void **pr, float *p2, float *p3, bool p4, bool p5)
{
    Renderable *renderable = (Renderable *)*pr;
    char *state = (char *)renderable->vf68();
    if (state == 0)
    {
        return;
    }
    if (*(int *)(state + 0x218) != frameStamp)
    {
        int tmp18;
        int tmp1c;
        float radius;
        Math::Vector4f centre;
        void *subset;
        Owner *owner;
        bool layoutChanged = *(int *)(state + 0x214) != layoutStamp;
        tmp18 = -1;
        owner = (Owner *)renderable->vf38();
        if (owner == 0 || (owner->vfa4() & 0x100000) == 0)
        {
            tmp1c = renderable->vf6c();
        }
        else
        {
            owner->vf178((bool *)&tmp1c, (float *)&tmp18);
        }
        subset = 0;
        if (p5)
        {
            subset = LightSubsetOf(renderable);
        }
        SetSunOf(state, subset, p2, p3, layoutChanged);
        radius = 0.0f;
        centre.x = 0.0f;
        centre.y = 0.0f;
        centre.z = 0.0f;
        BoundsOf(owner, renderable, state, &centre.x, &radius);
        bool bVar1;
        if (layoutChanged)
        {
            bVar1 = true;
        }
        else
        {
            bVar1 = false;
            if (*(int *)(state + 0x210) != lightsStamp)
            {
                bVar1 = true;
            }
        }
        char cVar2 = renderable->vf78();
        levelDynamic.ChooseFor(&centre, radius, state, layoutChanged, 1, tmp1c, tmp18, 0xff, 0);
        if (cVar2 == 0 || bVar1)
        {
            levelStatic.ChooseFor(&centre, radius, state + 0x10, layoutChanged, 0, tmp1c, tmp18, 0xff, subset);
            probes.ChooseFor(&centre, radius, state + 0x20, layoutChanged, 0, tmp1c, tmp18, 0xff, 0);
        }
        else
        {
            levelStatic.AdvanceGroupFades(state + 0x10, layoutChanged);
            probes.AdvanceGroupFades(state + 0x20, layoutChanged);
        }
        if (p4)
        {
            if (bVar1)
            {
                ambient.ChooseFor(&centre, radius, state + 0x30, layoutChanged, 0, tmp1c, tmp18, 0xff, 0);
            }
            else
            {
                ambient.AdvanceGroupFades(state + 0x30, layoutChanged);
            }
        }
        *(int *)(state + 0x210) = lightsStamp;
        *(int *)(state + 0x214) = layoutStamp;
    }
}

// From
// src/Rendering/0x00464560_Renderer_LightManagerDefault_ChooseForMoving.cpp
// FUNCTION: 0x00464560
void Renderer::LightManagerDefault::ChooseForMoving(Graphics::IRenderableNode **pr, Math::Vector4f *p2,
                                                    Math::Vector4f *p3, bool p4)
{

    GraphicsStructures::ObjectNode *node = *pr ? (GraphicsStructures::ObjectNode *)((char *)*pr - 0x180) : 0;
    Graphics::IRenderableNode *renderable = (Graphics::IRenderableNode *)(node + 1);
    LightStateOwner *state = (LightStateOwner *)renderable->GetLightState();
    if (!state || state->frameStamp == frameStamp)
        return;
    state->frameStamp = frameStamp;
    bool changed = state->layoutStamp != layoutStamp;
    int flags = renderable->GetRoomId();
    void *subset = LightSubsetOf(renderable);
    SetSunOf(state, subset, &p2->x, &p3->x, changed);
    void *owner = renderable->GetOwnerObject();
    *(float *)&p2 = 0.0f;
    Math::Vector4f centre;
    centre.x = 0.0f;
    centre.y = 0.0f;
    centre.z = 0.0f;
    BoundsOf(owner, renderable, state, &centre.x, (float *)&p2);
    bool atOnce;
    if (changed || state->lightsStamp != lightsStamp)
        atOnce = true;
    else
        atOnce = false;
    figureDynamic.ChooseFor(&centre, *(float *)&p2, state, changed, 1, flags, -1, 0xff, 0);
    figureStatic.ChooseFor(&centre, *(float *)&p2, &state->staticGroup, changed, 0, flags, -1, 0xff, subset);
    probes.ChooseFor(&centre, *(float *)&p2, &state->probeGroup, changed, 0, flags, -1, 0xff, 0);
    if (p4)
    {
        if (atOnce)
            ambient.ChooseFor(&centre, *(float *)&p2, &state->ambientGroup, changed, 0, flags, -1, 0xff, 0);
        else
            ambient.AdvanceGroupFades(&state->ambientGroup, changed);
    }
    if (g_graphicsDetailLevel == 0 && figureStatic.references.size() > 1 && p3->x == 0.0f && p3->y == 0.0f &&
        p3->z == 0.0f)
    {
        General::SafePointer<ObjectNodeLightReference> *handle =
            VectorAtOrEmpty<General::SafePointer<ObjectNodeLightReference> >(&figureStatic.references, &p3->x, 1);
        GraphicsStructures::ObjectNodeLight *light = (GraphicsStructures::ObjectNodeLight *)handle->Get()->unk18;
        Math::Vector4f position;
        position.x = 0.0f;
        position.y = 0.0f;
        position.z = 0.0f;
        ((GraphicsStructures::ILight *)((char *)light + 0x180))->GetPosition(&position.x);
        Math::Vector4f color;
        color.x = 0.0f;
        color.y = 0.0f;
        color.z = 0.0f;
        color.w = 0.0f;
        light->Color(&color.x);
        Math::Vector4f sun;
        sun.x = 0.0f;
        sun.y = 0.0f;
        sun.z = 0.0f;
        sun.w = 1.0f;
        Math::Vector4f direction;
        if (fabs(centre.x - position.x) > 0.001f || fabs(centre.y - position.y) > 0.001f ||
            fabs(centre.z - position.z) > 0.001f)
        {
            *(__m128 *)&direction = _mm_sub_ps(*(__m128 *)&centre, *(__m128 *)&position);
            MovingVector3 result;
            MovingVector3 *normalized = MovingVector3::Normalized(&result, (MovingVector3 *)&direction);
            sun = SunDirection(normalized->x, normalized->y, normalized->z);
        }
        else
        {
            sun = SunDirection(0.0f, 1.0f, 0.0f);
        }
        state->SetSun(&sun.x, &color.x);
    }
    state->lightsStamp = lightsStamp;
    state->layoutStamp = layoutStamp;
}

// From
// src/Rendering/0x00464BE0_Renderer_LightManagerDefault_LightManagerDefault.cpp
// FUNCTION: 0x00464BE0
Renderer::LightManagerDefault::LightManagerDefault(void *scene) : Graphics::ISceneSubManager(1, scene)
{
    float fVar1;
    float fVar2;
    void *self = this;
    Aligned4f d;
    Aligned4f out;
    unk9C = 0.0f;
    unkA0 = 0.0f;
    unkA4 = 0.0f;
    unkA8 = 1.0f;
    unkB8 = 1.0f;
    unkAC = 0.0f;
    unkB0 = 0.0f;
    unkB4 = 0.0f;
    unkBC = 0.0f;
    if ((MovingVector3::UnitZ::s_guard & 1) == 0)
    {
        MovingVector3::UnitZ::s_guard = MovingVector3::UnitZ::s_guard | 1;
        MovingVector3::UnitZ::s_vector.x = 0.0f;
        MovingVector3::UnitZ::s_vector.y = 0.0f;
        MovingVector3::UnitZ::s_vector.z = 1.0f;
    }
    fVar1 = -MovingVector3::UnitZ::s_vector.y;
    fVar2 = -MovingVector3::UnitZ::s_vector.z;
    shadowDirection.x = -MovingVector3::UnitZ::s_vector.x;
    shadowDirection.y = fVar1;
    shadowDirection.z = fVar2;
    ((volatile int &)lightsStamp) = 1;
    ((volatile int &)layoutStamp) = 1;
    ((volatile int &)frameStamp) = 1;
    unkE0 = 0.0f;
    unkE4 = 0.0f;
    unkE8 = 0.0f;
    sunDirection.x = 0.0f;
    sunDirection.y = 0.0f;
    sunDirection.z = 0.0f;
    ((volatile float &)sunDirection.w) = 1.0f;
    sunColorLevel.x = 0.0f;
    sunColorLevel.y = 0.0f;
    sunColorLevel.z = 0.0f;
    ((volatile float &)sunColorLevel.w) = 0.0f;
    sunColorFigures.x = 0.0f;
    sunColorFigures.y = 0.0f;
    sunColorFigures.z = 0.0f;
    ((volatile float &)sunColorFigures.w) = 0.0f;
    ((volatile bool &)useLightSubsets) = true;
    float one = 0.0f;
    ApplyQuality();
    d.v[0] = one;
    d.v[1] = one;
    d.v[2] = -1.0f;
    d.v[3] = one;
    float *p = SunQuaternion::FromDirectionZUp(out.v, d.v);
    unkAC = p[0];
    unkB0 = p[1];
    unkB4 = p[2];
    unkB8 = p[3];
    unk9C = unkAC;
    unkA0 = unkB0;
    unkA4 = unkB4;
    unkA8 = unkB8;
}

// From src/Rendering/0x00464E30_Renderer_LightManagerDefault_OnObjectAdded.cpp
// FUNCTION: 0x00464E30
void Renderer::LightManagerDefault::AddObject(void *object)
{
    char *base = object ? (char *)object - 8 : 0;
    void *iface = base + 8;
    LightVector *lights = ((GetLightsFn *)(*(void ***)iface))[0x2d](iface);
    unsigned count = lights->size();
    unsigned i = 0;
    int added = 0;
    while (i < count)
    {
        if (LightDomain((*lights)[i]) == 1)
        {
            if (LightType((*lights)[i]) == 1)
            {
                if (static_cast<GraphicsStructures::ObjectNodePointLight *>((*lights)[i])->IsStatic())
                    figureStatic.Insert(static_cast<GraphicsStructures::ObjectNodePointLight *>((*lights)[i]));
                else
                    figureDynamic.Insert(static_cast<GraphicsStructures::ObjectNodePointLight *>((*lights)[i]));
            }
        }
        else if (LightType((*lights)[i]) == 1)
        {
            if (static_cast<GraphicsStructures::ObjectNodePointLight *>((*lights)[i])->IsStatic())
            {
                levelStatic.Insert(static_cast<GraphicsStructures::ObjectNodePointLight *>((*lights)[i]));
                ++pointLightsOther;
                ++added;
            }
            else
            {
                levelDynamic.Insert(static_cast<GraphicsStructures::ObjectNodePointLight *>((*lights)[i]));
                ++pointLights;
            }
        }
        else if (LightType((*lights)[i]) == 2)
        {
            ambient.Insert(static_cast<GraphicsStructures::ObjectNodePointLight *>((*lights)[i]));
            ++lightsOfType2;
            ++added;
        }
        else if (LightType((*lights)[i]) == 3)
        {
            probes.Insert(static_cast<GraphicsStructures::ObjectNodePointLight *>((*lights)[i]));
            ++lightsOfType3;
            ++added;
        }
        ++i;
    }
    if (added != 0)
        MarkChanged();
}

// From
// src/Rendering/0x00465190_Renderer_LightManagerDefault_OnObjectRemoved.cpp
// FUNCTION: 0x00465190
void Renderer::LightManagerDefault::RemoveObject(void *object)
{
    char *base = object ? (char *)object - 8 : 0;
    void *iface = base + 8;
    LightVector *lights = ((GetLightsFn *)(*(void ***)iface))[0x2d](iface);
    unsigned count = lights->size();
    unsigned i = 0;
    while (i < count)
    {
        if (LightDomain((*lights)[i]) == 1)
        {
            if (LightType((*lights)[i]) == 1)
            {
                if (static_cast<GraphicsStructures::ObjectNodePointLight *>((*lights)[i])->IsStatic())
                    figureStatic.Erase(static_cast<GraphicsStructures::ObjectNodePointLight *>((*lights)[i]));
                else
                    figureDynamic.Erase(static_cast<GraphicsStructures::ObjectNodePointLight *>((*lights)[i]));
            }
        }
        else if (LightType((*lights)[i]) == 1)
        {
            if (static_cast<GraphicsStructures::ObjectNodePointLight *>((*lights)[i])->IsStatic())
            {
                levelStatic.Erase(static_cast<GraphicsStructures::ObjectNodePointLight *>((*lights)[i]));
                --pointLightsOther;
            }
            else
            {
                levelDynamic.Erase(static_cast<GraphicsStructures::ObjectNodePointLight *>((*lights)[i]));
                --pointLights;
            }
        }
        else if (LightType((*lights)[i]) == 2)
        {
            ambient.Erase(static_cast<GraphicsStructures::ObjectNodePointLight *>((*lights)[i]));
            --lightsOfType2;
        }
        else if (LightType((*lights)[i]) == 3)
        {
            probes.Erase(static_cast<GraphicsStructures::ObjectNodePointLight *>((*lights)[i]));
            --lightsOfType3;
        }
        ++i;
    }
    if (count > 0)
        MarkChanged();
}

// From src/Rendering/0x004654E0_Renderer_LightManagerDefault_ChooseLightsOf.cpp
// FUNCTION: 0x004654E0
void Renderer::LightManagerDefault::ChooseLightsOf(LightSourceObject *volatile obj)
{
    LightSourceObject *o = obj;
    int kind = o->GetKind();
    if (kind == 1 || kind == 10 || kind == 8)
    {
        if ((o->flags & 0x4000) == 0)
        {
            bool a = false;
            bool b = false;
            o = o->GetOwnerObject();
            if (o != 0)
            {
                if (o->GetFlags() & 0x10000)
                {
                    a = true;
                    b = true;
                }
            }
            ChooseForLevel((void **)&obj, &sunDirection.x, &sunColorLevel.x, a, b);
            return;
        }
        ChooseForMoving((Graphics::IRenderableNode **)&obj, &sunDirection, &sunColorFigures, false);
    }
}
