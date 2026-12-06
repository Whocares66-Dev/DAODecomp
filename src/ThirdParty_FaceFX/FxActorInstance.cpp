#include <math.h>
#include <new>
#include "OC3Ent/Face/FxActorInstance.h"
#include "OC3Ent/Face/FxActor.h"
#include "OC3Ent/Face/FxAnim.h"
#include "OC3Ent/Face/FxClass.h"
#include "OC3Ent/Face/FxCompiledFaceGraph.h"

namespace OC3Ent
{
namespace Face
{

template <> __forceinline FxArray<FxChannelNodeState>::FxArray(unsigned int length)
{
    capacity = length;
    if (length == 0)
        data = 0;
    else
        data = static_cast<FxChannelNodeState *>(FxAlloc(length * sizeof(*data)));
    count = 0;
}

FxClass *g_fxActorInstanceClass;
extern FxClass *g_fxNamedObjectClass;

static FxObject *ReturnNullObject()
{
    return 0;
}

static __forceinline bool EqualNames(FxName &name, const FxName &other)
{
    if (name.entry)
        return *name.entry == *other.entry;
    name.entry = FxName::NullName.entry;
    return *name.entry == *other.entry;
}

static __forceinline FxAnimGroup *GetGroup(FxActor *actor, unsigned index)
{
    unsigned count = actor->animGroups.count;
    FxAnimGroup *group;
    if (index == 0)
    {
        group = &actor->defaultGroup;
    }
    else if (index <= count)
    {
        group = &actor->animGroups.data[index - 1];
    }
    else
    {
        index -= count + 1;
        if (!actor->animGroupList.head)
        {
            actor->animGroupList.head = static_cast<FxAnimGroupNode *>(FxAlloc(sizeof(FxAnimGroupNode)));
            FxAnimGroupNode::Construct(actor->animGroupList.head);
            actor->animGroupList.head->next = actor->animGroupList.head;
            actor->animGroupList.head->prev = actor->animGroupList.head;
        }
        FxAnimGroupNode *node = actor->animGroupList.head->next;
        for (unsigned i = index; i; --i)
            node = node->next;
        group = &node->group;
    }
    return group;
}

static __forceinline FxAnim *FindAnim(FxActor *actor, const FxName &animation, const FxName &group)
{
    const unsigned arrayCount = actor->animGroups.count;
    unsigned count = arrayCount;
    if (!actor->animGroupList.head)
    {
        actor->animGroupList.head = static_cast<FxAnimGroupNode *>(FxAlloc(sizeof(FxAnimGroupNode)));
        FxAnimGroupNode::Construct(actor->animGroupList.head);
        actor->animGroupList.head->next = actor->animGroupList.head;
        actor->animGroupList.head->prev = actor->animGroupList.head;
    }
    FxAnimGroupNode *node = actor->animGroupList.head->next;
    if (!actor->animGroupList.head)
    {
        actor->animGroupList.head = static_cast<FxAnimGroupNode *>(FxAlloc(sizeof(FxAnimGroupNode)));
        FxAnimGroupNode::Construct(actor->animGroupList.head);
        actor->animGroupList.head->next = actor->animGroupList.head;
        actor->animGroupList.head->prev = actor->animGroupList.head;
    }
    FxAnimGroupNode *end = actor->animGroupList.head;
    unsigned index = 0;
    if (node != end)
    {
        do
        {
            FxName &candidate = node->group.name;
            bool same;
            if (candidate.entry)
            {
                same = *candidate.entry == *group.entry;
            }
            else
            {
                candidate.entry = FxName::NullName.entry;
                same = *candidate.entry == *group.entry;
            }
            if (same)
            {
                count = index + arrayCount + 1;
                goto found;
            }
            node = node->next;
            ++index;
        } while (node != end);
    }
    for (index = 0; index < count; ++index)
    {
        FxName &candidate = actor->animGroups.data[index].name;
        bool same;
        if (candidate.entry)
        {
            same = *candidate.entry == *group.entry;
        }
        else
        {
            candidate.entry = FxName::NullName.entry;
            same = *candidate.entry == *group.entry;
        }
        if (same)
        {
            count = index + 1;
            goto found;
        }
    }
    if (EqualNames(actor->defaultGroup.name, group))
    {
        count = 0;
        goto found;
    }
    return 0;

found:
    index = count;
    if (index == ~0u)
        return 0;
    FxAnimGroup *g = GetGroup(actor, index);
    count = g->anims.count;
    for (index = 0; index < count; ++index)
    {
        if (EqualNames(g->anims.data[index].name, animation))
        {
            if (index != ~0u)
                return &g->anims.data[index];
            break;
        }
    }
    return 0;
}

// FUNCTION: 0x00A0B820
FxActorInstancePlaybackState::FxActorInstancePlaybackState()
{
    startTime = -2147483648.0;
    anim = 0;
    started = false;
    position = -2147483648.0f;
    ignoreNegativeTime = false;
    startOffset = -2147483648.0f;
    state = 2;
}

// FUNCTION: 0x00A0B8A0
FxClass *FUN_00A0B8A0()
{
    return new FxClass("FxActorInstance", 0,
                       g_fxNamedObjectClass ? g_fxNamedObjectClass
                                            : (g_fxNamedObjectClass = FxNamedObject::ConstructClassDesc()),
                       sizeof(FxActorInstance), ReturnNullObject);
}

// FUNCTION: 0x00A0B930
FxActorInstancePlaybackState::~FxActorInstancePlaybackState()
{
}

// FUNCTION: 0x00A0B990
void FxActorInstance::StopAnim()
{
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

// FUNCTION: 0x00A0B9E0
void FxActorInstance::SetChannelTiming(int mode, float toValue, float duration, int nextMode, float nextValue,
                                       float nextDuration)
{
    unsigned remaining = channels.count;
    if (remaining > 0)
    {
        int interpolationMode = FUN_00A0B7E0(mode);
        float zero = 0.0f;
        unsigned i = 0;
        do
        {
            channels.data[i].fromValue =
                mode == 3 || mode == 4 || mode == 5 ? channels.data[i].startValue : channels.data[i].currentValue;
            channels.data[i].toValue = toValue;
            channels.data[i].nextValue = nextValue;
            channels.data[i].rate = zero == duration ? zero : 1.0f / duration;
            channels.data[i].nextRate = zero == nextDuration ? zero : 1.0f / nextDuration;
            channels.data[i].startTime = 0.0;
            channels.data[i].mode = interpolationMode;
            channels.data[i].nextMode = nextMode;
            channels.data[i].started = false;
            ++i;
        } while (--remaining);
    }
}

// FUNCTION: 0x00A0BAF0
int FxActorInstance::Tick(double time, float position)
{
    FxCompiledFaceGraph *graph = &actor->compiled;
    int result = 2;
    if (playback.state != result)
    {
        if (playback.anim)
        {
            FxArray<FxMasterBoneListEntry> *nodes = &actor->bones.bones;
            unsigned i;
            unsigned count = nodes->count;
            for (i = 0; i < count; i++)
                nodes->data[i].weight = nodes->data[i].defaultWeight;
            unsigned pairs = playback.anim->values.count;
            for (i = 0; i < pairs; i++)
            {
                FxAnim::NamedValue &pair = playback.anim->values.data[i];
                float value = pair.value;
                unsigned n = nodes->count;
                unsigned j;
                for (j = 0; j < n; j++)
                {
                    FxName &name = nodes->data[j].bone.name;
                    bool equal = EqualNames(name, pair.name);
                    if (equal)
                    {
                        if (j != 0xffffffff)
                            nodes->data[j].weight = value;
                        break;
                    }
                }
            }
            if (playback.state == 1)
            {
                double diff = playback.startTime - -2147483648.0;
                if (diff < 1.1920928955078125e-07 && diff > -1.1920928955078125e-07)
                {
                    float start = playback.anim->startTime;
                    if (!(start < 0.0f) || playback.ignoreNegativeTime)
                        playback.startOffset = 0.0f;
                    else
                        playback.startOffset = (float)fabs(start);
                    playback.startTime = time;
                }
                if (position < 0.0f)
                {
                    playback.position = (float)(time - playback.startTime) - playback.startOffset;
                }
                else
                {
                    playback.position = position;
                    playback.startTime = time - position - playback.startOffset;
                }
                unsigned curves = playback.anim->curves.count;
                for (i = 0; i < curves; i++)
                {
                    FxAnimCurve *curve = &playback.anim->curves.data[i];
                    int index = graph->FindNodeIndex(curve->name);
                    if (index != -1)
                    {
                        FxCompiledFaceGraphNode *node = &graph->nodes.data[index];
                        node->trackValue = curve->EvaluateAt(playback.position);
                    }
                }
            }
            graph->Update(playback.position, &channels, &isNoWorkFrame);
            if (playback.state == 1 && playback.position >= playback.anim->endTime)
            {
                playback.group = FxName::NullName;
                playback.animation = FxName::NullName;
                playback.startTime = -2147483648.0;
                playback.anim = 0;
                playback.started = 0;
                playback.position = -2147483648.0f;
                playback.ignoreNegativeTime = 0;
                playback.startOffset = -2147483648.0f;
                playback.state = 2;
            }
            if (playback.state == 1 && !playback.started && playback.position >= 0.0f)
            {
                playback.started = 1;
                return 0;
            }
        }
        result = playback.state;
    }
    else
    {
        if (forceTick)
        {
            graph->Update((float)time, &channels, &isNoWorkFrame);
            result = 1;
        }
        else if (hasCurrentTimeNodes)
            graph->Update((float)time, &channels, &isNoWorkFrame);
    }
    return result;
}

static inline void SwapChannelPtr(FxChannelNodeState *&a, FxChannelNodeState *&b)
{
    FxChannelNodeState *tmp = a;
    a = b;
    b = tmp;
}

static inline void SwapChannelUint(unsigned int &a, unsigned int &b)
{
    unsigned int tmp = a;
    a = b;
    b = tmp;
}

// FUNCTION: 0x00A0BE50
template <> void FxArray<FxChannelNodeState>::Reserve(unsigned int newCapacity)
{
    if (newCapacity > capacity)
    {
        FxArray pending(newCapacity);
        for (; pending.count < count; ++pending.count)
        {
            const FxChannelNodeState *source = static_cast<FxChannelNodeState *volatile &>(data) + pending.count;
            FxChannelNodeState *destination = pending.data + pending.count;
            new (destination) FxChannelNodeState(*source);
        }
        SwapChannelPtr(data, pending.data);
        SwapChannelUint(capacity, pending.capacity);
        SwapChannelUint(count, pending.count);
    }
}

// FUNCTION: 0x00A0BED0
template <> void FxArray<FxChannelNodeState>::PushBack(const FxChannelNodeState &item)
{
    if (count >= capacity)
    {
        FxArray replacement(capacity == 0 ? 1 : capacity * 2);
        for (; replacement.count < count; ++replacement.count)
        {
            const FxChannelNodeState *source = static_cast<FxChannelNodeState *volatile &>(data) + replacement.count;
            FxChannelNodeState *destination = replacement.data + replacement.count;
            new (destination) FxChannelNodeState(*source);
        }
        new (replacement.data + replacement.count) FxChannelNodeState(item);
        ++replacement.count;
        SwapChannelPtr(data, replacement.data);
        SwapChannelUint(capacity, replacement.capacity);
        SwapChannelUint(count, replacement.count);
    }
    else
    {
        new (data + count) FxChannelNodeState(item);
        ++count;
    }
}

// FUNCTION: 0x00A0BF90
template <> void FxArray<FxChannelNodeState>::Clear()
{
    FxFree(data, capacity * sizeof(*data));
    data = 0;
    count = 0;
    capacity = 0;
}

// FUNCTION: 0x00A0BFC0
FxActorInstance::~FxActorInstance()
{
    if (actor)
        actor->RemoveInstance(this);
}

// FUNCTION: 0x00A0C060
FxClass *FxActorInstance::vf00()
{
    FxClass *type = g_fxActorInstanceClass;
    if (!type)
        g_fxActorInstanceClass = type = FUN_00A0B8A0();
    return type;
}

// FUNCTION: 0x00A0C080
void FxActorInstance::vf04()
{
    FxClass *type = g_fxActorInstanceClass;
    if (!type)
        g_fxActorInstanceClass = type = FUN_00A0B8A0();
    type->GetCurrentVersion();
}

// FUNCTION: 0x00A0C0A0
bool FxActorInstance::PlayAnim(const FxName &animation, const FxName &group, bool flag)
{
    playback.group = FxName::NullName;
    playback.animation = FxName::NullName;
    FxActor *a = actor;
    playback.startTime = -2147483648.0;
    playback.position = -2147483648.0f;
    playback.anim = 0;
    playback.started = 0;
    playback.startOffset = -2147483648.0f;
    playback.ignoreNegativeTime = 0;
    playback.state = 2;
    playback.anim = FindAnim(a, animation, group);
    if (playback.anim)
    {
        playback.group = group;
        playback.animation = animation;
        playback.ignoreNegativeTime = flag;
        playback.state = 1;
        return true;
    }
    return false;
}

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
            int index = graph->FindNodeIndex(curve->name);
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

// FUNCTION: 0x00A0C5C0 OC3Ent::Face::FxActorInstance::`scalar deleting destructor'

// FUNCTION: 0x00A0C5E0
void FxActorInstance::SetActor(void *value)
{
    FxActor *target = static_cast<FxActor *>(value);
    bool same = false;
    if (actor && target && actor == target)
        same = true;
    if (actor)
    {
        if (!same)
            actor->RemoveInstance(this);
        FxChannelNodeState *old = static_cast<FxChannelNodeState *volatile &>(channels.data);
        static_cast<FxChannelNodeState *volatile &>(channels.data) = 0;
        unsigned capacity = static_cast<volatile unsigned &>(channels.capacity);
        static_cast<volatile unsigned &>(channels.capacity) = 0;
        static_cast<volatile unsigned &>(channels.count) = 0;
        FxFree(old, capacity * sizeof(*old));
        actor = 0;
    }
    actor = target;
    if (target)
    {
        if (!same)
            target->AddInstance(this);
        unsigned count = actor->compiled.nodes.count;
        channels.Reserve(count);
        for (; count > 0; --count)
        {
            FxChannelNodeState state;
            state.startValue = 0.0f;
            state.fromValue = 0.0f;
            state.toValue = 0.0f;
            state.mode = 3;
            state.nextValue = 0.0f;
            state.nextMode = 6;
            state.currentValue = 0.0f;
            state.started = false;
            state.rate = 0.0f;
            state.nextRate = 0.0f;
            state.startTime = -2147483648.0f;
            state.outputValue = 0.0f;
            channels.PushBack(state);
        }
    }
}

// FUNCTION: 0x00A0C6C0
FxActorInstance::FxActorInstance(void *target)
    : actor(0), hasCurrentTimeNodes(false), forceTick(false), isNoWorkFrame(false)
{
    SetActor(target);
}

// Folded with Stub::NoOp at 0x005BDCF0.
void FxActorInstance::vf10()
{
}

// Folded with Stub::NoOp at 0x005BDCF0.
void FxActorInstance::vf14()
{
}

} // namespace Face
} // namespace OC3Ent
