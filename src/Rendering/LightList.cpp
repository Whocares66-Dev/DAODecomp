// The original translation unit of the object 0x004632F0..0x004655A0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

// Scene headers supply their own VC8 container layouts.
#define DAO_VECTOR4F_OUT_OF_LINE_ASSIGNMENT
#include "Quaternion.h"
#include "Renderer/LightList.h"
#include "Renderer/LightGroup.h"
#include "Renderer/LightSlot.h"
#include "Renderer/ObjectNodeLightReference.h"
#include "Renderer/Renderer.h"
#include "GraphicsStructures/Object.h"
#include "GraphicsStructures/ObjectNodeLight.h"
#include "GraphicsStructures/ObjectNodePointLight.h"
#include "ECBase/ECStaticArray.h"

typedef General::SafePointer<Renderer::ObjectNodeLightReference> LightPointer;

namespace Renderer
{
template <class T> static __forceinline T &AtOrEmpty(std::vector<T> &v, unsigned index)
{
    if (index < v.size())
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

#include "Renderer/LightManagerDefault.h"
#undef DAO_VECTOR4F_OUT_OF_LINE_ASSIGNMENT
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

// FUNCTION: 0x00461EB0
bool __cdecl Renderer::LightList::LightBefore(const void *a, const void *b)
{
    const GraphicsStructures::ObjectNodeLight *pa = static_cast<const GraphicsStructures::ObjectNodeLight *>(a);
    const GraphicsStructures::ObjectNodeLight *pb = static_cast<const GraphicsStructures::ObjectNodeLight *>(b);
    if (pa->priority == 1 && pb->priority == 0)
        return true;
    if (pa->priority != 0 || pb->priority != 1)
    {
        if (pa->version < pb->version)
            return true;
        if (pa->version <= pb->version && pa->score > pb->score)
            return true;
    }
    return false;
}

// FUNCTION: 0x00461F10
void Renderer::LightList::SetLimits(int count, bool (*before)(const void *, const void *))
{
    capacity = count;
    comparator = reinterpret_cast<int>(before);
}

// FUNCTION: 0x00461F20
int __stdcall Renderer::LightList::AdvanceGroupFades(LightGroup &group, bool atOnce)
{
    return group.AdvanceFades(atOnce);
}

// From
// src/Rendering/0x004632F0_Renderer_LightManagerDefault_LightManagerDefault.cpp
// FUNCTION: 0x004632F0
Renderer::LightManagerDefault::~LightManagerDefault()
{
}

// FUNCTION: 0x00463DB0 std::vector<General::SafePointer<Renderer::ObjectNodeLightReference>>::push_back

// FUNCTION: 0x00463E40
void Renderer::LightList::ChooseFor(void *centre, float radius, void *groupStorage, bool layoutChanged,
                                    bool requireOwnerFlag, int room, int otherRoom, unsigned mask, void *subsetStorage)
{
    LightGroup *group = static_cast<LightGroup *>(groupStorage);
    bool priorityReset = false;
    unsigned count = references.size();
    if (!count)
    {
        group->ClearKeepStorage();
        return;
    }

    LightRef *lights = references.Begin();

    const ECBase::ECStaticArray<int> *subset = static_cast<const ECBase::ECStaticArray<int> *>(subsetStorage);
    for (unsigned n = 0; n < count; ++n)
    {
        GraphicsStructures::ObjectNodeLight *light =
            reinterpret_cast<GraphicsStructures::ObjectNodeLight *>(lights[n].Get()->unk18);
        if (subset && light->canBeOccluded && !ContainsLightId(*subset, light->mmhId))
        {
            light->score = 0.0f;
            continue;
        }
        if (requireOwnerFlag)
        {
            GraphicsStructures::Object *owner = light->owner;
            if (!owner || !(owner->GetFlags() & 1))
            {
                light->score = 0.0f;
                continue;
            }
        }
        light->Score(static_cast<const Math::Vector4f *>(centre), radius, room, otherRoom);
    }

    unsigned chosenCount = 0;
    if (reinterpret_cast<GraphicsStructures::ObjectNodeLight *>(lights->Get()->unk18)->score > 0.0f)
        chosenCount = 1;
    if (count > 1)
    {
        typedef struct LightList::LightBefore Order;
        std::sort(std::_Checked_base(references.begin()), std::_Checked_base(references.end()), Order());

        chosenCount = 0;
        for (unsigned n = 0; n < count; ++n)
        {
            if (reinterpret_cast<GraphicsStructures::ObjectNodeLight *>(lights[n].Get()->unk18)->score > 0.0f)
                ++chosenCount;
        }
        if (reinterpret_cast<GraphicsStructures::ObjectNodeLight *>(lights->Get()->unk18)->priority == true)
            priorityReset = true;
    }

    int removedSlots;
    if (priorityReset || layoutChanged)
    {
        group->ClearKeepStorage();
        removedSlots = 0;
    }
    else
    {
        removedSlots = group->AdvanceFades(0);
    }
    unsigned limit = capacity;
    if (chosenCount >= limit)
        chosenCount = limit;
    unsigned slots = group->size();
    for (unsigned i = 0; i < slots; ++i)
    {
        // (*group)[i] written out so that the out-of-range side can hold a dead block
        LightSlot **ref;
        if (group->size() > i)
            ref = &group->slots.ElementAt(i);
        else
        {
            // HACK(0x00463E40): repeated range test, deleted after register colouring (emits nothing). The two
            // reads of chosenCount raise its colouring priority above subsetStorage's so chosenCount takes ebx
            // first, as in the exe.
            if (group->size() > i)
            {
                LightSlot *p = DAT_00C1EF24;  // HACK(0x00463E40): dead block, see above
                int a = p[0].fadeState;       // HACK(0x00463E40): dead block
                int b = p[1].fadeState;       // HACK(0x00463E40): dead block
                p[0].fadeState = chosenCount; // HACK(0x00463E40): dead block
                p[1].fadeState = chosenCount; // HACK(0x00463E40): dead block
                p[2].fadeState = a;           // HACK(0x00463E40): dead block
                p[3].fadeState = b;           // HACK(0x00463E40): dead block
            }
            ref = &DAT_00C1EF24;
        }
        (*ref)->chosen = false;
    }

    for (unsigned n = 0; n < chosenCount; ++n)
    {
        for (unsigned i = 0; i < slots; ++i)
        {
            // (*group)[i] written out so that the out-of-range side can hold a dead block
            LightSlot **sref;
            if (group->size() > i)
                sref = &group->slots.ElementAt(i);
            else
            {
                // HACK(0x00463E40): repeated range test, deleted after register colouring (emits nothing). Its
                // `break` keeps `slots` live in the block; the five temporaries fill the last free register, so
                // the pressure marker gives the inner-loop `slots` piece one more reload and c2 drops it
                // (memory compares on `slots`, as in the exe).
                if (group->size() > i)
                {
                    LightSlot *p = DAT_00C1EF24; // HACK(0x00463E40): dead block, see above
                    int a = p[0].fadeState;      // HACK(0x00463E40): dead block
                    int b = p[1].fadeState;      // HACK(0x00463E40): dead block
                    int c = p[2].fadeState;      // HACK(0x00463E40): dead block
                    int d = p[3].fadeState;      // HACK(0x00463E40): dead block
                    int e = p[4].fadeState;      // HACK(0x00463E40): dead block
                    if (b == (int)mask)          // HACK(0x00463E40): dead block
                        p[5].fadeState = a;      // HACK(0x00463E40): dead block
                    p[0].fadeState = b;          // HACK(0x00463E40): dead block
                    p[1].fadeState = c;          // HACK(0x00463E40): dead block
                    p[2].fadeState = d;          // HACK(0x00463E40): dead block
                    p[3].fadeState = e;          // HACK(0x00463E40): dead block
                    p[4].fadeState = a;          // HACK(0x00463E40): dead block
                    break;                       // HACK(0x00463E40): dead block
                }
                sref = &DAT_00C1EF24;
            }
            LightSlot *slot = *sref;
            ObjectNodeLightReference *candidateRef = lights[n].Get();
            if (candidateRef->unk18 == slot->light.Get()->unk18)
            {
                slot->chosen = true;
                if (slot->fadeState == 3)
                    slot->SetFadeState(1);
                goto nextLight;
            }
        }
        if (slots < capacity)
        {
            bool fade = removedSlots > 0 && !layoutChanged && !priorityReset;
            --removedSlots;
            group->AddLight(lights[n], true, fade);
            ++slots;
        }
    nextLight:;
    }

    for (unsigned i = 0; i < slots; ++i)
    {
        // (*group)[i] written out so that the out-of-range side can hold a dead block
        LightSlot **ref;
        if (group->size() > i)
            ref = &group->slots.ElementAt(i);
        else
        {
            // HACK(0x00463E40): repeated range test, deleted after register colouring (emits nothing). While CON(3)
            // is coloured, `cmp b, mask` reaches the pressure limit and kills the Loop-4 `slots` piece (memory
            // compares, no ebx in this loop); the `!= 3` test gives CON(3) its references; the four repeated
            // range tests keep groupStorage's priority above candidateRef's.
            if (group->size() > i)
            {
                LightSlot *p = DAT_00C1EF24;      // HACK(0x00463E40): dead block
                int a = p[0].fadeState;           // HACK(0x00463E40): dead block
                int b = p[1].fadeState;           // HACK(0x00463E40): dead block
                if (b == (int)mask)               // HACK(0x00463E40): dead block
                    p[2].fadeState = a;           // HACK(0x00463E40): dead block
                if (b == removedSlots)            // HACK(0x00463E40): dead block
                    p[3].fadeState = a;           // HACK(0x00463E40): dead block
                p[0].fadeState = b;               // HACK(0x00463E40): dead block
                p[1].fadeState = a;               // HACK(0x00463E40): dead block
                if (DAT_00C1EF24->fadeState != 3) // HACK(0x00463E40): dead block
                    DAT_00C1EF24->fadeState = 3;  // HACK(0x00463E40): dead block
                if (group->size() > i)            // HACK(0x00463E40): dead block
                    _invalid_parameter_noinfo();  // HACK(0x00463E40): dead block
                if (group->size() > i)            // HACK(0x00463E40): dead block
                    _invalid_parameter_noinfo();  // HACK(0x00463E40): dead block
                if (group->size() > i)            // HACK(0x00463E40): dead block
                    _invalid_parameter_noinfo();  // HACK(0x00463E40): dead block
                if (group->size() > i)            // HACK(0x00463E40): dead block
                    _invalid_parameter_noinfo();  // HACK(0x00463E40): dead block
            }
            ref = &DAT_00C1EF24;
        }
        LightSlot *slot = *ref;
        if (!slot->chosen && slot->fadeState != 3)
            slot->SetFadeState(3);
    }
    if (group->size() > 1)
        group->Sort();
    if (priorityReset || layoutChanged)
        group->AdvanceFades(layoutChanged);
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
            ((VectorAtOrEmpty<General::SafePointer<ObjectNodeLightReference> > *)&figureStatic.references)->AtOrEmpty(1);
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
            Math::Vector4f result;
            Math::Vector4f *normalized = Vector3::Normalized(&result, &direction);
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

// FUNCTION: 0x00464A30
Renderer::LightList::LightList() : references(0)
{
}

// FUNCTION: 0x00464A50
void Renderer::LightList::Insert(GraphicsStructures::ObjectNodePointLight *light)
{
    bool found = false;
    unsigned count = references.size();
    for (unsigned i = 0; i < count; ++i)
    {
        if (found)
            break;
        if (AtOrEmpty(references, i).Get()->unk18 == reinterpret_cast<int>(light))
            found = true;
    }
    if (!found)
    {
        ObjectNodeLightReference *node = new ObjectNodeLightReference(reinterpret_cast<int>(light));
        LightPointer reference(node);
        references.push_back(reference);
    }
}

// FUNCTION: 0x00464B50
void Renderer::LightList::Erase(int id)
{
    unsigned count = references.size();
    for (unsigned i = 0; i < count; ++i)
    {
        if (AtOrEmpty(references, i).Get()->unk18 == id)
        {
            AtOrEmpty(references, i) = 0;
            references.RemoveAtSwap(i);
            return;
        }
    }
}

// From
// src/Rendering/0x00464BE0_Renderer_LightManagerDefault_LightManagerDefault.cpp
// FUNCTION: 0x00464BE0
Renderer::LightManagerDefault::LightManagerDefault(void *scene) : Graphics::ISceneSubManager(1, scene)
{
    float fVar1;
    float fVar2;
    void *self = this;
    Math::Vector4f d;
    Quaternion out;
    unk9C = 0.0f;
    unkA0 = 0.0f;
    unkA4 = 0.0f;
    unkA8 = 1.0f;
    unkB8 = 1.0f;
    unkAC = 0.0f;
    unkB0 = 0.0f;
    unkB4 = 0.0f;
    unkBC = 0.0f;
    const Vector3f &unitZ = Vector3f::UnitZ();
    fVar1 = -unitZ.y;
    fVar2 = -unitZ.z;
    shadowDirection.x = -unitZ.x;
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
    d.x = one;
    d.y = one;
    d.z = -1.0f;
    d.w = one;
    float *p = (float *)Quaternion::FromDirectionZUp(&out, &d);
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
