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
template <> void std::vector<LightPointer>::push_back(const LightPointer &);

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
} // namespace Renderer

namespace Renderer
{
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

// FUNCTION: 0x004632D0
Renderer::LightList::~LightList()
{
    score = 0;
    count = 0;
}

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
