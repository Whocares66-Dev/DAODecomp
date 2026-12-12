// The original translation unit of the object 0x00461EB0..0x004655A0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

// Scene headers supply their own VC8 container layouts.
#include "PCH/GraphicsPCH.h"
#include "Math/Vector3Normalized.h"
#include "IRoomLayout.h"
#include "IAreaLayout.h"
#include "EC/ChunkManager.h"
#include "Renderer/LightSlot.h"
#include "Renderer/ObjectNodeLightReference.h"
#include "GraphicsStructures/ObjectNodePointLight.h"
#include "GraphicsStructures/ObjectNodeMesh.h"
#include "GraphicsStructures/Object.h"
#include "Renderer/LightManagerDefault.h"
#include "Math/PointUA4f.h"
#include "Math/Point4f.h"
#include "General/SafePointerBodies.h"

typedef General::SafePointer<Renderer::ObjectNodeLightReference> LightPointer;

namespace Renderer
{
inline bool LightList::LightBefore::operator()(LightPointer &left, LightPointer &right) const
{
    return LightList::LightBefore(left.Get()->node, right.Get()->node);
}

} // namespace Renderer

static inline bool ContainsLightId(const FixedArray<int> &subset, int id)
{
    unsigned total = subset.count;
    const int *ids = subset.Data();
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

extern int g_graphicsDetailLevel;

inline Math::Vector4f SunDirection(float x, float y, float z)
{
    Math::Vector4f v;
    v.x = x;
    v.y = y;
    v.z = z;
    v.w = 1.0f;
    return v;
}

typedef ECBase::ECDynArray<GraphicsStructures::ILight *> LightVector;

// FUNCTION: 0x00461EB0
bool __cdecl Renderer::LightList::LightBefore(const GraphicsStructures::ObjectNodeLight *a,
                                              const GraphicsStructures::ObjectNodeLight *b)
{
    if (a->priority == 1 && b->priority == 0)
        return true;
    if (a->priority != 0 || b->priority != 1)
    {
        if (a->version < b->version)
            return true;
        if (a->version <= b->version && a->score > b->score)
            return true;
    }
    return false;
}

// FUNCTION: 0x00461F10
void Renderer::LightList::SetLimits(int count, Comparator score)
{
    capacity = count;
    comparator = score;
}

// FUNCTION: 0x00461F20
int Renderer::LightList::AdvanceGroupFades(LightGroup &group, bool atOnce)
{
    return group.AdvanceFades(atOnce);
}

unsigned char g_textureManagerCreated;

// FUNCTION: 0x00461F40
void Renderer::LightManagerDefault::MarkChanged()
{
    unsigned v = static_cast<unsigned>(lightsStamp);
    if (v < 0xFFFFFFFFu)
    {
        lightsStamp = static_cast<int>(v + 1);
    }
    else
    {
        lightsStamp = 1;
    }
}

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

// FUNCTION: 0x00461FA0 Math::Vector4f::operator=

// FUNCTION: 0x00461FD0 Math::Vector4f::UnitW

// FUNCTION: 0x00462010
float *__cdecl Math::Vector4f::ScaledXYZ(float *out, const float *v, float s)
{
    out[0] = v[0];
    out[1] = v[1];
    out[2] = v[2];
    out[3] = v[3];
    Math::Vector4f t(s, s, s, 1.0f);
    _mm_store_ps(out, _mm_mul_ps(_mm_load_ps(out), t.v));
    return out;
}

// FUNCTION: 0x00462060
float *__cdecl Math::Vector4f::NormalizedXYZ(float *out, const float *v)
{
    Math::Vector4f local(v[0], v[1], v[2], v[3]);
    local.NormalizeW();
    float d = Dot4(local, local);
    if (d <= Math::EPSILON)
    {
        static Math::Vector4f s_unitX(1.0f, 0.0f, 0.0f, 0.0f);
        out[0] = s_unitX.x;
        out[1] = s_unitX.y;
        out[2] = s_unitX.z;
        out[3] = s_unitX.w;
        return out;
    }
    float inv = 1.0f / sqrtf(d);
    out[0] = local.x;
    out[1] = local.y;
    out[2] = local.z;
    out[3] = local.w;
    Math::Vector4f result(_mm_load_ps(out));
    local.x = inv;
    local.y = inv;
    local.z = inv;
    local.w = 1.0f;
    _mm_store_ps(out, _mm_mul_ps(result.v, local.v));
    return out;
}

// Array construction emits the out-of-line default constructor used by the
// executable.
// FUNCTION: 0x00462180 Math::Point4f::Point4f
Math::Point4f *NewPoint4fArray(unsigned int count)
{
    return new Math::Point4f[count];
}

// FUNCTION: 0x004621A0
Math::VectorUA4f::VectorUA4f(const Math::Vector4f &o)
{
    x = o.x;
    y = o.y;
    z = o.z;
    w = o.w;
}

// FUNCTION: 0x004621D0
bool __cdecl Renderer::LightList::ScoreGreater(LightPointer *a, LightPointer *b)
{
    const ObjectNodeLightReference *first = a->Get();
    double score = first->node->score;
    const ObjectNodeLightReference *second = b->Get();
    if (score > second->node->score)
        return true;
    return false;
}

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

// FUNCTION: 0x00462290
bool Renderer::LightManagerDefault::GetShadowDirection(float *out)
{
    memcpy(out, &shadowDirection, 3 * sizeof(float));
    out[3] = 1.0f;
    return true;
}

// FUNCTION: 0x004622C0
FixedArray<int> *Renderer::LightManagerDefault::LightSubsetOf(Graphics::IRenderableNode *renderable)
{
    if (useLightSubsets)
    {
        IAreaLayout *l = layout;
        int id = renderable->lightSubsetId;
        if (l != 0 && id != -1)
        {
            return l->lightSubsets + id;
        }
    }
    return 0;
}

// FUNCTION: 0x004622F0 ECBase::ECDynArray<General::SafePointer<Renderer::ObjectNodeLightReference> >::At

// FUNCTION: 0x00462320
Renderer::LightSlot *Renderer::LightGroup::SlotAt(unsigned int index)
{
    return slots[index];
}

// FUNCTION: 0x00462360
void Renderer::LightManagerDefault::PrepareFrame()
{
    NextFrame();
    Graphics::ISceneInstance *s = ISceneSubManager_data.scene;
    IAreaLayout *lay = s->layout;
    layout = lay;
    if (lay != 0)
    {
        if (lay->layoutType == 1)
        {
            shadowDirection.v = lay->sunlightDirection.v;
            return;
        }
        if (lay->layoutType == 2)
        {
            IRoomLayout *f = s->focusObject;
            if (f != 0 && f->dynShadowEnabled != 0)
            {
                Math::Vector4f pos;
                Math::Vector4f focus;
                focus.x = f->dynShadowDirection.x;
                focus.y = f->dynShadowDirection.y;
                focus.z = f->dynShadowDirection.z;
                focus.w = f->dynShadowDirection.w;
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
                    shadowDirection.NormalizedW(
                        Math::Vector4f::NormalizedXYZ(&n.x, &Math::Vector4f::SubHomogeneous(&d, &hp, &focus)->x));
                    return;
                }
                shadowDirection.NormalizedW(&focus.x);
            }
        }
    }
}

// FUNCTION: 0x00462470
void Renderer::LightManagerDefault::SetSunOf(LightState *state, FixedArray<int> *subset, float *direction,
                                             float *colour, bool atOnce)
{
    float k = 1.0f;
    if (subset != 0 && sunOccludable && (subset->Size() == 0 || *subset->Data() != -1))
    {
        k = 0.1f;
    }
    state->EaseSun(k, atOnce);
    k = state->sunShare;
    float v[4];
    memcpy(v, colour, sizeof(v));
    v[0] = v[0] * k;
    v[1] = v[1] * k;
    v[2] = v[2] * k;
    state->SetSun(direction, v);
}

static inline const float *Components(const Math::Vector4f &v)
{
    return &v.x;
}

// FUNCTION: 0x00462520
void Renderer::LightManagerDefault::BoundsOf(Graphics::IBaseObject *owner, Graphics::IRenderableNode *renderable,
                                             LightStateOwner *state, float *outCentre, float *outRadius)
{
    float r = 0.0f;
    Math::Vector4f c;
    c.x = 0.0f;
    c.y = 0.0f;
    c.z = 0.0f;
    if (state->useOwnerBounds != 0)
    {
        if (!owner->GetWorldBoundingSphere(&c, &r))
        {
            c.NormalizedW(Components(owner->GetPlace()));
        }
    }
    else
    {
        Math::Sphere *p = renderable->GetBoundingSphere();
        if (p != 0)
        {
            c.v = p->center.v;
            r = p->radius;
        }
        else
        {
            renderable->GetWorldPosition(&c.x);
        }
    }
    _mm_store_ps(outCentre, c.v);
    *outRadius = r;
}

// FUNCTION: 0x004625D0
bool Renderer::LightManagerDefault::GetSun(float *outDirection, float *outLevelColour, float *outFigureColour,
                                           unsigned char *outOccludable)
{
    bool result = false;
    IAreaLayout *layout = ISceneSubManager_data.scene->layout;
    if (layout != 0)
    {
        if (layout->layoutType == 1)
        {
            memcpy(outDirection, &layout->sunlightDirection, 3 * sizeof(float));
            outDirection[3] = 1.0f;
            memcpy(outLevelColour, &layout->sunlightColor, 4 * sizeof(float));
            memcpy(outFigureColour, &layout->sunlightCharacterColor, 4 * sizeof(float));
            *outOccludable = layout->bf0;
            result = true;
        }
        else if (layout->layoutType == 2)
        {
            memcpy(outDirection, &shadowDirection, 3 * sizeof(float));
            outDirection[3] = 1.0f;
            memcpy(outLevelColour, &Math::PointUA4f::GetOrigin(), sizeof(Math::PointUA4f));
            memcpy(outFigureColour, &Math::PointUA4f::GetOrigin(), sizeof(Math::PointUA4f));
            *outOccludable = 0;
            result = true;
        }
    }
    if (!result)
    {
        const Math::Vector4f *sun = Math::Vector4f::UnitW();
        if (outDirection != &sun->x)
        {
            memcpy(outDirection, sun, sizeof(*sun));
        }
        memcpy(outFigureColour, &Math::PointUA4f::GetOrigin(), sizeof(Math::PointUA4f));
        memcpy(outLevelColour, outFigureColour, sizeof(Math::PointUA4f));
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
            LightPointer &entry = references[i];
            if (entry.Get()->node)
                entry.Get()->node->RefreshBrightness();
            ++i;
        } while (i < count);
    }
}

// FUNCTION: 0x00462800
void Renderer::LightManagerDefault::BeginUpdate(Graphics::ISceneInstance *unused1, void *unused2)
{
    GetSun(&sunDirection.x, &sunColorLevel.x, &sunColorFigures.x, &sunOccludable);
    levelDynamic.RefreshBrightness();
    levelStatic.RefreshBrightness();
}

// FUNCTION: 0x00462840 ECBase::ECDynArray<General::SafePointer<Renderer::ObjectNodeLightReference> *>::Back

// FUNCTION: 0x004628A0
template <>
void General::SafePointerList<Renderer::ObjectNodeLightReference>::RemoveReference(LightPointer *ref,
                                                                                   unsigned char weak)
{
    LightPointer **begin;
    LightPointer **end;
    list.GetRange(&begin, &end);
    LightPointer **it = begin;
    if (begin < end)
    {
        do
        {
            if (*it == ref)
            {
                list.RemoveAt(it - begin);
                break;
            }
            ++it;
        } while (it < end);
    }
    if (strongCount != 0)
    {
        if (weak == 0)
        {
            strongCount = strongCount - 1;
        }
        if (strongCount == 0)
        {
            delete this;
        }
    }
}

// FUNCTION: 0x00462920 General::SafePointer<Renderer::ObjectNodeLightReference>::Reset

// FUNCTION: 0x00462940 std::vector<General::SafePointer<Renderer::ObjectNodeLightReference> >::_Destroy

// FUNCTION: 0x00462970 std::vector<General::SafePointer<Renderer::ObjectNodeLightReference> >::_Tidy

// FUNCTION: 0x004629C0
template <>
void General::SafePointerList<Renderer::ObjectNodeLightReference>::AddReference(LightPointer *ref, unsigned char weak)
{
    list.push_back(ref);
    if (weak == 0)
    {
        strongCount++;
    }
}

// FUNCTION: 0x004629E0 General::SafePointer<Renderer::ObjectNodeLightReference>::SafePointer

// FUNCTION: 0x00462A10 General::SafePointer<Renderer::ObjectNodeLightReference>::operator=

// FUNCTION: 0x00462A50 std::swap<General::SafePointer<Renderer::ObjectNodeLightReference> >

// FUNCTION: 0x00462AD0 std::_Push_heap<General::SafePointer<Renderer::ObjectNodeLightReference> *,int,General::SafePointer<Renderer::ObjectNodeLightReference>,Renderer::LightList::LightBefore>

// FUNCTION: 0x00462BA0 std::_Rotate<General::SafePointer<Renderer::ObjectNodeLightReference> *,int,General::SafePointer<Renderer::ObjectNodeLightReference> >

// FUNCTION: 0x00462CC0 General::SafePointer<Renderer::ObjectNodeLightReference>::SafePointer

// FUNCTION: 0x00462CE0 General::SafePointer<Renderer::ObjectNodeLightReference>::operator=

// FUNCTION: 0x00462D10 ECBase::ECDynArray<General::SafePointer<Renderer::ObjectNodeLightReference> >::~ECDynArray

// FUNCTION: 0x00462D20 std::fill<General::SafePointer<Renderer::ObjectNodeLightReference> *,General::SafePointer<Renderer::ObjectNodeLightReference> >

// FUNCTION: 0x00462D50 std::_Med3<General::SafePointer<Renderer::ObjectNodeLightReference> *,Renderer::LightList::LightBefore>

// FUNCTION: 0x00462DF0 std::_Adjust_heap<General::SafePointer<Renderer::ObjectNodeLightReference> *,int,General::SafePointer<Renderer::ObjectNodeLightReference>,Renderer::LightList::LightBefore>

// FUNCTION: 0x00462EE0 std::_Uninit_copy<General::SafePointer<Renderer::ObjectNodeLightReference> *,General::SafePointer<Renderer::ObjectNodeLightReference> * >

// FUNCTION: 0x00462F80 std::_Pop_heap<General::SafePointer<Renderer::ObjectNodeLightReference> *,int,General::SafePointer<Renderer::ObjectNodeLightReference>,Renderer::LightList::LightBefore>

// The list destructor calls the folded vector::empty at 0x0086BEE0 twice.
template __declspec(noinline) bool std::vector<LightPointer *>::empty() const;

// FUNCTION: 0x00463010
template <> General::SafePointerList<Renderer::ObjectNodeLightReference>::~SafePointerList()
{
    while (!list.empty())
    {
        list.Back();
        *list.Back() = 0;
        list.Back();
    }
}

int Renderer::LightManagerDefault::lightsOfType3;

int Renderer::LightManagerDefault::lightsOfType2;

int Renderer::LightManagerDefault::pointLightsOther;

int Renderer::LightManagerDefault::pointLights;

namespace Renderer
{
// FUNCTION: 0x004630A0 stdext::unchecked_copy<General::SafePointer<Renderer::ObjectNodeLightReference> *,General::SafePointer<Renderer::ObjectNodeLightReference> *>

// FUNCTION: 0x004630E0 std::_Uninit_fill_n<General::SafePointer<Renderer::ObjectNodeLightReference> *,unsigned int,General::SafePointer<Renderer::ObjectNodeLightReference> >

// FUNCTION: 0x00463180 std::_Median<General::SafePointer<Renderer::ObjectNodeLightReference> *,Renderer::LightList::LightBefore>

// FUNCTION: 0x00463230 std::_Make_heap<General::SafePointer<Renderer::ObjectNodeLightReference> *,int,General::SafePointer<Renderer::ObjectNodeLightReference>,Renderer::LightList::LightBefore>

// FUNCTION: 0x00463280
ObjectNodeLightReference::ObjectNodeLightReference(GraphicsStructures::ObjectNodeLight *p)
{
    node = p;
}

// FUNCTION: 0x004632B0
ObjectNodeLightReference::~ObjectNodeLightReference()
{
    node = 0;
}

} // namespace Renderer

// FUNCTION: 0x004632D0
Renderer::LightList::~LightList()
{
    comparator = 0;
    capacity = 0;
}

// FUNCTION: 0x004632F0
Renderer::LightManagerDefault::~LightManagerDefault()
{
}

// FUNCTION: 0x004633A0 General::SafePointerList<Renderer::ObjectNodeLightReference>::`scalar deleting destructor'

// FUNCTION: 0x004633C0 std::vector<General::SafePointer<Renderer::ObjectNodeLightReference> >::erase

// FUNCTION: 0x00463430 stdext::_Unchecked_move_backward<General::SafePointer<Renderer::ObjectNodeLightReference> *,General::SafePointer<Renderer::ObjectNodeLightReference> *>

// FUNCTION: 0x00463470 std::_Unguarded_partition<General::SafePointer<Renderer::ObjectNodeLightReference> *,Renderer::LightList::LightBefore>

// FUNCTION: 0x004636B0 std::_Insertion_sort<General::SafePointer<Renderer::ObjectNodeLightReference> *,Renderer::LightList::LightBefore>

// FUNCTION: 0x00463790 Renderer::ObjectNodeLightReference::`scalar deleting destructor'

// FUNCTION: 0x004637B0 Renderer::LightManagerDefault::`scalar deleting destructor'

// FUNCTION: 0x004637D0 std::vector<General::SafePointer<Renderer::ObjectNodeLightReference> >::_Ufill

// FUNCTION: 0x00463810 std::_Sort_heap<General::SafePointer<Renderer::ObjectNodeLightReference> *,Renderer::LightList::LightBefore>

// FUNCTION: 0x00463870 std::vector<General::SafePointer<Renderer::ObjectNodeLightReference> >::_Umove<General::SafePointer<Renderer::ObjectNodeLightReference> *>

// FUNCTION: 0x004638A0 std::vector<General::SafePointer<Renderer::ObjectNodeLightReference> >::_Insert_n

// FUNCTION: 0x00463B40 std::_Sort<General::SafePointer<Renderer::ObjectNodeLightReference> *,int,Renderer::LightList::LightBefore>

// FUNCTION: 0x00463C30 std::vector<General::SafePointer<Renderer::ObjectNodeLightReference> >::resize

// FUNCTION: 0x00463D20 std::vector<General::SafePointer<Renderer::ObjectNodeLightReference> >::insert

// FUNCTION: 0x00463DB0 std::vector<General::SafePointer<Renderer::ObjectNodeLightReference>>::push_back

// FUNCTION: 0x00463E40
void Renderer::LightList::ChooseFor(const Math::Vector4f *centre, float radius, LightGroup *group, bool layoutChanged,
                                    bool requireOwnerFlag, int room, int otherRoom, unsigned mask,
                                    FixedArray<int> *subsetStorage)
{
    bool priorityReset = false;
    unsigned count = references.size();
    if (!count)
    {
        group->ClearKeepStorage();
        return;
    }

    LightPointer *lights = references.Begin();

    const FixedArray<int> *subset = subsetStorage;
    for (unsigned n = 0; n < count; ++n)
    {
        GraphicsStructures::ObjectNodeLight *light = lights[n].Get()->node;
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
        light->Score(centre, radius, room, otherRoom);
    }

    unsigned chosenCount = 0;
    if (lights->Get()->node->score > 0.0f)
        chosenCount = 1;
    if (count > 1)
    {
        typedef struct LightList::LightBefore Order;
        std::sort(std::_Checked_base(references.begin()), std::_Checked_base(references.end()), Order());

        chosenCount = 0;
        for (unsigned n = 0; n < count; ++n)
        {
            if (lights[n].Get()->node->score > 0.0f)
                ++chosenCount;
        }
        if (lights->Get()->node->priority == true)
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
    const unsigned wanted = chosenCount < capacity ? chosenCount : capacity;
    unsigned slots = group->size();
    for (unsigned i = 0; i < slots; ++i)
    {
        (*group)[i]->chosen = false;
    }

    for (unsigned n = 0; n < wanted; ++n)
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
                    LightSlot *p = group->slots.s_default; // HACK(0x00463E40): dead block, see above
                    int a = p[0].fadeState;            // HACK(0x00463E40): dead block
                    int b = p[1].fadeState;            // HACK(0x00463E40): dead block
                    int c = p[2].fadeState;            // HACK(0x00463E40): dead block
                    int d = p[3].fadeState;            // HACK(0x00463E40): dead block
                    int e = p[4].fadeState;            // HACK(0x00463E40): dead block
                    if (b == (int)mask)                // HACK(0x00463E40): dead block
                        p[5].fadeState = a / b;        // HACK(0x00463E40): dead block
                    p[0].fadeState = b;                // HACK(0x00463E40): dead block
                    p[1].fadeState = c;                // HACK(0x00463E40): dead block
                    p[2].fadeState = d;                // HACK(0x00463E40): dead block
                    p[3].fadeState = e;                // HACK(0x00463E40): dead block
                    p[4].fadeState = a;                // HACK(0x00463E40): dead block
                    break;                             // HACK(0x00463E40): dead block
                }
                sref = &group->slots.s_default;
            }
            LightSlot *slot = *sref;
            ObjectNodeLightReference *candidateRef = lights[n].Get();
            if (candidateRef->node == slot->light.Get()->node)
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
            // compares, no ebx in this loop); the `!= 3` test gives CON(3) its references; the three repeated
            // range tests keep group's priority above candidateRef's.
            if (group->size() > i)
            {
                LightSlot *p = group->slots.s_default;  // HACK(0x00463E40): dead block
                int a = p[0].fadeState;                 // HACK(0x00463E40): dead block
                int b = p[1].fadeState;                 // HACK(0x00463E40): dead block
                if (b == (int)mask)                     // HACK(0x00463E40): dead block
                    p[2].fadeState = a;                 // HACK(0x00463E40): dead block
                if (b == removedSlots)                  // HACK(0x00463E40): dead block
                    p[3].fadeState = a;                 // HACK(0x00463E40): dead block
                p[0].fadeState = b;                     // HACK(0x00463E40): dead block
                p[1].fadeState = a;                     // HACK(0x00463E40): dead block
                if (group->slots.s_default->fadeState != 3) // HACK(0x00463E40): dead block
                    group->slots.s_default->fadeState = 3;  // HACK(0x00463E40): dead block
                if (group->size() > i)                  // HACK(0x00463E40): dead block
                    _invalid_parameter_noinfo();        // HACK(0x00463E40): dead block
                if (group->size() > i)                  // HACK(0x00463E40): dead block
                    _invalid_parameter_noinfo();        // HACK(0x00463E40): dead block
                if (group->size() > i)                  // HACK(0x00463E40): dead block
                    _invalid_parameter_noinfo();        // HACK(0x00463E40): dead block
            }
            ref = &group->slots.s_default;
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

// FUNCTION: 0x00464200
void Renderer::LightManagerDefault::ChooseForPoint(const Math::Vector4f *place, float radius, LightState *state,
                                                   unsigned char mask)
{
    if (mask & 1)
    {
        levelDynamic.ChooseFor(place, radius, &state->dynamicGroup, 0, 1, -1, -1, 0xff, 0);
    }
    if (mask & 2)
    {
        ambient.ChooseFor(place, radius, &state->ambientGroup, 0, 0, -1, -1, 0xff, 0);
    }
    if (mask & 4)
    {
        levelStatic.ChooseFor(place, radius, &state->staticGroup, 0, 0, -1, -1, 0xff, 0);
    }
    if (mask & 8)
    {
        probes.ChooseFor(place, radius, &state->probeGroup, 0, 0, -1, -1, 0xff, 0);
    }
    if (mask & 0x10)
    {
        figureStatic.ChooseFor(place, radius, &state->staticGroup, 0, 0, -1, -1, 0xff, 0);
    }
    if (mask & 0x20)
    {
        figureDynamic.ChooseFor(place, radius, &state->dynamicGroup, 0, 0, -1, -1, 0xff, 0);
    }
}

// FUNCTION: 0x00464310
void Renderer::LightManagerDefault::ChooseForLevel(Graphics::IRenderableNode **pr, float *p2, float *p3, bool p4,
                                                   bool p5)
{
    Graphics::IRenderableNode *renderable = *pr;
    LightStateOwner *state = static_cast<LightStateOwner *>(renderable->GetLightState());
    if (state == 0)
    {
        return;
    }
    if (state->frameStamp != frameStamp)
    {
        int otherRoom;
        int room;
        float radius;
        Math::Vector4f centre;
        FixedArray<int> *subset;
        Graphics::IBaseObject *owner;
        bool layoutChanged = state->layoutStamp != layoutStamp;
        otherRoom = -1;
        owner = renderable->GetOwnerObject();
        if (owner == 0 || (owner->GetFlags() & 0x100000) == 0)
        {
            room = renderable->GetRoomId();
        }
        else
        {
            owner->GetRoomIds(&room, &otherRoom);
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
        bool lightsChanged;
        if (layoutChanged)
        {
            lightsChanged = true;
        }
        else
        {
            lightsChanged = false;
            if (state->lightsStamp != lightsStamp)
            {
                lightsChanged = true;
            }
        }
        bool canReuseStaticLights = renderable->slot1E();
        levelDynamic.ChooseFor(&centre, radius, &state->dynamicGroup, layoutChanged, 1, room, otherRoom, 0xff, 0);
        if (canReuseStaticLights == 0 || lightsChanged)
        {
            levelStatic.ChooseFor(&centre, radius, &state->staticGroup, layoutChanged, 0, room, otherRoom, 0xff,
                                  subset);
            probes.ChooseFor(&centre, radius, &state->probeGroup, layoutChanged, 0, room, otherRoom, 0xff, 0);
        }
        else
        {
            levelStatic.AdvanceGroupFades(state->staticGroup, layoutChanged);
            probes.AdvanceGroupFades(state->probeGroup, layoutChanged);
        }
        if (p4)
        {
            if (lightsChanged)
            {
                ambient.ChooseFor(&centre, radius, &state->ambientGroup, layoutChanged, 0, room, otherRoom, 0xff, 0);
            }
            else
            {
                ambient.AdvanceGroupFades(state->ambientGroup, layoutChanged);
            }
        }
        state->lightsStamp = lightsStamp;
        state->layoutStamp = layoutStamp;
    }
}

// FUNCTION: 0x00464560
void Renderer::LightManagerDefault::ChooseForMoving(Graphics::IRenderableNode **pr, Math::Vector4f *p2,
                                                    Math::Vector4f *p3, bool p4)
{

    GraphicsStructures::ObjectNodeMesh *mesh = static_cast<GraphicsStructures::ObjectNodeMesh *>(*pr);
    LightStateOwner *state = static_cast<LightStateOwner *>(mesh->GetLightState());
    if (!state || state->frameStamp == frameStamp)
        return;
    state->frameStamp = frameStamp;
    bool changed = state->layoutStamp != layoutStamp;
    int flags = mesh->GetRoomId();
    FixedArray<int> *subset = LightSubsetOf(mesh);
    SetSunOf(state, subset, &p2->x, &p3->x, changed);
    Graphics::IBaseObject *owner = mesh->GetOwnerObject();
    float radius = 0.0f;
    Math::Vector4f centre;
    centre.x = 0.0f;
    centre.y = 0.0f;
    centre.z = 0.0f;
    BoundsOf(owner, mesh, state, &centre.x, &radius);
    bool atOnce;
    if (changed || state->lightsStamp != lightsStamp)
        atOnce = true;
    else
        atOnce = false;
    figureDynamic.ChooseFor(&centre, radius, &state->dynamicGroup, changed, 1, flags, -1, 0xff, 0);
    figureStatic.ChooseFor(&centre, radius, &state->staticGroup, changed, 0, flags, -1, 0xff, subset);
    probes.ChooseFor(&centre, radius, &state->probeGroup, changed, 0, flags, -1, 0xff, 0);
    if (p4)
    {
        if (atOnce)
            ambient.ChooseFor(&centre, radius, &state->ambientGroup, changed, 0, flags, -1, 0xff, 0);
        else
            ambient.AdvanceGroupFades(state->ambientGroup, changed);
    }
    if (g_graphicsDetailLevel == 0 && figureStatic.references.size() > 1 && p3->x == 0.0f && p3->y == 0.0f &&
        p3->z == 0.0f)
    {
        LightPointer *handle = figureStatic.references.At(1);
        GraphicsStructures::ObjectNodePointLight *light =
            static_cast<GraphicsStructures::ObjectNodePointLight *>(handle->Get()->node);
        Math::Vector4f position;
        position.x = 0.0f;
        position.y = 0.0f;
        position.z = 0.0f;
        light->GetPosition(&position.x);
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
            direction.v = _mm_sub_ps(centre.v, position.v);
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

// FUNCTION: 0x004648F0 ECBase::ECDynArray<General::SafePointer<Renderer::ObjectNodeLightReference> >::ECDynArray

// FUNCTION: 0x00464960 ECBase::ECDynArray<General::SafePointer<Renderer::ObjectNodeLightReference> >::RemoveAtSwap
template <> void ECBase::ECDynArray<LightPointer>::RemoveAtSwap(unsigned int index)
{
    if (index < size())
    {
        *(begin() + index) = *(end() - 1);
        unsigned int n = size();
        resize(n - 1, LightPointer());
    }
}

// FUNCTION: 0x00464A30
Renderer::LightList::LightList() : references(0)
{
}

// FUNCTION: 0x00464A50
void Renderer::LightList::Insert(GraphicsStructures::ObjectNodeLight *light)
{
    bool found = false;
    unsigned count = references.size();
    for (unsigned i = 0; i < count; ++i)
    {
        if (found)
            break;
        if (references[i].Get()->node == light)
            found = true;
    }
    if (!found)
    {
        ObjectNodeLightReference *node = new ObjectNodeLightReference(light);
        LightPointer reference(node);
        references.push_back(reference);
    }
}

// FUNCTION: 0x00464B50
void Renderer::LightList::Erase(GraphicsStructures::ObjectNodeLight *light)
{
    unsigned count = references.size();
    for (unsigned i = 0; i < count; ++i)
    {
        if (references[i].Get()->node == light)
        {
            references[i] = 0;
            references.RemoveAtSwap(i);
            return;
        }
    }
}

static inline Math::Vector4f InitialShadowDirection()
{
    const Vector3f &unitZ = Vector3f::UnitZ();
    return Math::Vector4f(-unitZ.x, -unitZ.y, -unitZ.z);
}

// FUNCTION: 0x00464BE0
Renderer::LightManagerDefault::LightManagerDefault(void *scene)
    : Graphics::ISceneSubManager(1, scene), unk9C(0.0f, 0.0f, 0.0f, 1.0f), unkAC(0.0f, 0.0f, 0.0f, 1.0f), unkBC(0.0f),
      shadowDirection(InitialShadowDirection()), lightsStamp(1), layoutStamp(1), frameStamp(1), unkE0(0.0f, 0.0f, 0.0f),
      sunDirection(0.0f, 0.0f, 0.0f, 1.0f), sunColorLevel(0.0f, 0.0f, 0.0f, 0.0f),
      sunColorFigures(0.0f, 0.0f, 0.0f, 0.0f), useLightSubsets(true)
{
    Math::Vector4f d;
    Quaternion out;
    ApplyQuality();
    d.x = 0.0f;
    d.y = 0.0f;
    d.z = -1.0f;
    d.w = 0.0f;
    unkAC = *Quaternion::FromDirectionZUp(&out, &d);
    unk9C = unkAC;
}

// FUNCTION: 0x00464E30
void Renderer::LightManagerDefault::AddObject(void *object)
{
    Graphics::IBaseObject *baseObject = static_cast<Graphics::IBaseObject *>(object);
    GraphicsStructures::Object *owner = static_cast<GraphicsStructures::Object *>(baseObject);
    LightVector *lights = owner->slot45();
    unsigned count = lights->size();
    unsigned i = 0;
    int added = 0;
    while (i < count)
    {
        if ((*lights)[i]->Get() == 1)
        {
            if ((*lights)[i]->vf10() == 1)
            {
                if (static_cast<GraphicsStructures::ObjectNodePointLight *>((*lights)[i])->IsStatic())
                    figureStatic.Insert(static_cast<GraphicsStructures::ObjectNodeLight *>((*lights)[i]));
                else
                    figureDynamic.Insert(static_cast<GraphicsStructures::ObjectNodeLight *>((*lights)[i]));
            }
        }
        else if ((*lights)[i]->vf10() == 1)
        {
            if (static_cast<GraphicsStructures::ObjectNodePointLight *>((*lights)[i])->IsStatic())
            {
                levelStatic.Insert(static_cast<GraphicsStructures::ObjectNodeLight *>((*lights)[i]));
                ++pointLightsOther;
                ++added;
            }
            else
            {
                levelDynamic.Insert(static_cast<GraphicsStructures::ObjectNodeLight *>((*lights)[i]));
                ++pointLights;
            }
        }
        else if ((*lights)[i]->vf10() == 2)
        {
            ambient.Insert(static_cast<GraphicsStructures::ObjectNodeLight *>((*lights)[i]));
            ++lightsOfType2;
            ++added;
        }
        else if ((*lights)[i]->vf10() == 3)
        {
            probes.Insert(static_cast<GraphicsStructures::ObjectNodeLight *>((*lights)[i]));
            ++lightsOfType3;
            ++added;
        }
        ++i;
    }
    if (added != 0)
        MarkChanged();
}

// FUNCTION: 0x00465190
void Renderer::LightManagerDefault::RemoveObject(void *object)
{
    Graphics::IBaseObject *baseObject = static_cast<Graphics::IBaseObject *>(object);
    GraphicsStructures::Object *owner = static_cast<GraphicsStructures::Object *>(baseObject);
    LightVector *lights = owner->slot45();
    unsigned count = lights->size();
    unsigned i = 0;
    while (i < count)
    {
        if ((*lights)[i]->Get() == 1)
        {
            if ((*lights)[i]->vf10() == 1)
            {
                if (static_cast<GraphicsStructures::ObjectNodePointLight *>((*lights)[i])->IsStatic())
                    figureStatic.Erase(static_cast<GraphicsStructures::ObjectNodeLight *>((*lights)[i]));
                else
                    figureDynamic.Erase(static_cast<GraphicsStructures::ObjectNodeLight *>((*lights)[i]));
            }
        }
        else if ((*lights)[i]->vf10() == 1)
        {
            if (static_cast<GraphicsStructures::ObjectNodePointLight *>((*lights)[i])->IsStatic())
            {
                levelStatic.Erase(static_cast<GraphicsStructures::ObjectNodeLight *>((*lights)[i]));
                --pointLightsOther;
            }
            else
            {
                levelDynamic.Erase(static_cast<GraphicsStructures::ObjectNodeLight *>((*lights)[i]));
                --pointLights;
            }
        }
        else if ((*lights)[i]->vf10() == 2)
        {
            ambient.Erase(static_cast<GraphicsStructures::ObjectNodeLight *>((*lights)[i]));
            --lightsOfType2;
        }
        else if ((*lights)[i]->vf10() == 3)
        {
            probes.Erase(static_cast<GraphicsStructures::ObjectNodeLight *>((*lights)[i]));
            --lightsOfType3;
        }
        ++i;
    }
    if (count > 0)
        MarkChanged();
}

// FUNCTION: 0x004654E0
void Renderer::LightManagerDefault::ChooseLightsOf(Graphics::IRenderableNode *obj)
{
    Graphics::IRenderableNode *o = obj;
    int kind = o->GetKind();
    if (kind == 1 || kind == 10 || kind == 8)
    {
        if ((o->flags & 0x4000) == 0)
        {
            bool a = false;
            bool b = false;
            Graphics::IBaseObject *owner = o->GetOwnerObject();
            if (owner != 0)
            {
                if (owner->GetFlags() & 0x10000)
                {
                    a = true;
                    b = true;
                }
            }
            ChooseForLevel(&obj, &sunDirection.x, &sunColorLevel.x, a, b);
            return;
        }
        ChooseForMoving(&obj, &sunDirection, &sunColorFigures, false);
    }
}

// the exe folds this body with Graphics::ISceneSubManager::OnObjectEvent (0x00810D30)
void Renderer::LightManagerDefault::OnObjectEvent(void *object, int kind)
{
    switch (kind)
    {
    case 1:
        RemoveObject(object);
        break;
    case 2:
        AddObject(object);
        break;
    }
}
