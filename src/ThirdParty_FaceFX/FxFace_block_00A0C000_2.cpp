#include <new>
#include "OC3Ent/Face/FxActorInstance.h"
#include "OC3Ent/Face/FxActor.h"
#include "OC3Ent/Face/FxAnim.h"
#include "OC3Ent/Face/FxCompiledFaceGraph.h"

using namespace OC3Ent::Face;

static __forceinline bool EqualNames(FxName &name, const FxName &other)
{
    if (name.entry)
        return *name.entry == *other.entry;
    name.entry = FxName::NullName.entry;
    return *name.entry == *other.entry;
}

struct FaceFXRefEntry
{
    FxName ref;
    float value;
};

// The array's storage base. Its destructor destroys the entries and frees the
// buffer; the unwind funclet of 0x00A0CD40 jumps straight to it at 0x00A0CCF0,
// where it folds with FxArray<FxAnim::NamedValue>::Clear (FxArray.cpp).
struct FaceFXArrayBase
{
    FaceFXRefEntry *data;
    unsigned int capacity;
    unsigned int size;
    __forceinline FaceFXArrayBase(unsigned int n) : capacity(AllocEntries(n)), size(0)
    {
    }
    ~FaceFXArrayBase();
    unsigned int AllocEntries(unsigned int n)
    {
        FaceFXRefEntry *p;
        if (n == 0)
            p = 0;
        else
            p = (FaceFXRefEntry *)OC3Ent::Face::FxAlloc(n * 8);
        data = p;
        return n;
    }
};
struct FaceFXRefArray : FaceFXArrayBase
{
    FaceFXRefArray(const FaceFXRefArray &other);
};

// From
// src/ThirdParty_FaceFX/0x00A0C370_OC3Ent_Face_FxActorInstance_PlayAnimAt.cpp
// FUNCTION: 0x00A0C370
void FxActorInstance::PlayAnimAt(const FxName &group, const FxName &animation, float time)
{
    PlayAnim(group, animation, false);
    SetChannelTiming(6, 0, 0, -1, 0, 0);
    if (playback.anim)
    {
        FxMasterBoneList *nodes = &actor->bones;
        unsigned i;
        unsigned count = nodes->bones.count;
        for (i = 0; i < count; i++)
            nodes->bones.data[i].weight = nodes->bones.data[i].defaultWeight;
        unsigned pairs = playback.anim->values.count;
        for (i = 0; i < pairs; i++)
        {
            FxAnim::NamedValue &pair = playback.anim->values.data[i];
            float value = pair.value;
            unsigned n = nodes->bones.count;
            unsigned j;
            for (j = 0; j < n; j++)
            {
                FxName &name = nodes->bones.data[j].bone.name;
                bool equal = EqualNames(name, pair.name);
                if (equal)
                {
                    if (j != 0xffffffff)
                        nodes->bones.data[j].weight = value;
                    break;
                }
            }
        }
        FxCompiledFaceGraph *graph = &actor->compiled;
        unsigned curves = playback.anim->curves.count;
        for (i = 0; i < curves; i++)
        {
            FxAnimCurve *curve = &playback.anim->curves.data[i];
            int index = graph->FUN_00A1AB50(curve->name);
            if (index != -1)
            {
                FxCompiledFaceGraphNode *node = &graph->nodes.data[index];
                node->trackValue = curve->EvaluateAt(time);
            }
        }
        graph->Update(time, &channels, &isNoWorkFrame);
    }
    playback.group = FxName::NullName;
    playback.animation = FxName::NullName;
    playback.startTime = -2147483648.0;
    playback.position = -2147483648.0f;
    playback.anim = 0;
    playback.started = false;
    playback.startOffset = -2147483648.0f;
    playback.ignoreNegativeTime = false;
    playback.state = 2;
}

// Same bytes as 0x00A0CCF0 (annotated in FxArray.cpp, where it folds).
FaceFXArrayBase::~FaceFXArrayBase()
{
    FaceFXRefEntry *end = data + size;
    for (FaceFXRefEntry *entry = data; entry != end; ++entry)
        if (entry)
            entry->ref.~FxName();
    OC3Ent::Face::FxFree(data, capacity * sizeof(*data));
    data = 0;
    size = 0;
    capacity = 0;
}

// From src/ThirdParty_FaceFX/0x00A0CD40_FUN_00A0CD40.cpp
// FUNCTION: 0x00A0CD40
FaceFXRefArray::FaceFXRefArray(const FaceFXRefArray &other) : FaceFXArrayBase(other.size)
{
    for (; size < other.size;)
    {
        const FaceFXRefEntry *s = other.data + size;
        FaceFXRefEntry *d = data + size;
        new (d) FaceFXRefEntry(*s);
        ++size;
    }
}
