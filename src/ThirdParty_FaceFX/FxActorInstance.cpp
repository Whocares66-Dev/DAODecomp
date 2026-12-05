#include "PCH/FaceFXPCH.h"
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

extern const float g_fxUnitRange[2];

static __forceinline FxChannelNodeState &stateAt(FxArray<FxChannelNodeState> *bank, unsigned int index)
{
    return bank->data[index];
}

static __forceinline bool nearZero(float x)
{
    float d = (float)(x - 0.0);
    return d < 1.1920928955078125e-07f && d > -1.1920928955078125e-07f;
}

static __forceinline float applyLinkFn(FxCompiledFaceGraphLink *link, float x)
{
    float r;
    switch (link->linkFnType)
    {
    case 1:
        if (link->params.count == 2)
            return x * link->params.data[0] + link->params.data[1];
        else if (link->params.count == 1)
            return link->params.data[0] * x;
        else
            return x;
    case 9:
        if (link->params.count > 0)
            return *link->params.data;
        else
            return 0.0f;
    case 5:
        return -x;
    case 6:
        if (!nearZero(x))
            return 1.0f / x;
        else
            return 0.0f;
    case 10:
        if (link->params.count == 4)
        {
            float *p = link->params.data;
            if ((p[3] > 0.0f && p[1] < x) || (p[3] <= 0.0f && x < p[1]))
                return (p[2] - p[1] * p[0]) + p[0] * x;
            else
                return p[2];
        }
        else if (link->params.count == 1)
        {
            if (x > 0.0f)
                return x * link->params.data[0];
            else
                return 0.0f;
        }
        else
        {
            return x;
        }
    case 7:
        return (float)(x <= 1.0f ? 1.0 : 1.0 / x);
    case 8:
        if (link->params.count > 0)
            return *link->params.data;
        else
            return 1.0f;
    case 3:
        if (link->params.count == 1)
            return x * x * x * link->params.data[0];
        else
            return x * x * x;
    case 2:
        if (link->params.count == 1)
        {
            float sign = x < 0.0f ? -1.0f : 1.0f;
            return x * x * sign * link->params.data[0];
        }
        else
        {
            float sign = x < 0.0f ? -1.0f : 1.0f;
            return x * x * sign;
        }
    case 4:
        if (0.0f == x)
        {
            return 0.0f;
        }
        else if (link->params.count == 1)
        {
            r = x < 0.0f ? -1.0f : 1.0f;
            float magnitude = (float)fabs(x);
            float root = (float)sqrt(magnitude);
            return root * r * link->params.data[0];
        }
        else
        {
            r = x < 0.0f ? -1.0f : 1.0f;
            float magnitude = (float)fabs(x);
            float root = (float)sqrt(magnitude);
            return root * r;
        }
    case 0:
        return 0.0;
    default:
        return 0.0f;
    }
}

static __forceinline float smoothHermite(float from, float to, float t)
{
    float z = 0.0f;
    float u = t <= 1.0f ? t : 1.0f;
    t = u >= z ? u : z;
    return ((from * 2.0 - to * 2.0) * t + (to * 3.0 - from * 3.0)) * t * t + from;
}

// FUNCTION: 0x00A19B60
void FxCompiledFaceGraph::Update(float time, FxArray<FxChannelNodeState> *states, bool *updated)
{
    unsigned int total = nodes.count;
    for (unsigned int i = 0; i < total; ++i)
    {
        unsigned int idx = i;
        FxCompiledFaceGraphNode &node = nodes.data[i];
        if (stateAt(states, idx).mode != 3)
        {
            if (!stateAt(states, idx).started)
            {
                stateAt(states, idx).startTime = time;
                stateAt(states, idx).started = true;
            }
            float t;
            if (nearZero(stateAt(states, idx).rate))
            {
                stateAt(states, idx).currentValue = stateAt(states, idx).toValue;
                if (time - stateAt(states, idx).startTime > 0 && stateAt(states, idx).nextMode != -1)
                {
                    stateAt(states, idx).startTime = time;
                    stateAt(states, idx).started = true;
                    stateAt(states, idx).fromValue =
                        (stateAt(states, idx).nextMode == 3 || stateAt(states, idx).nextMode == 4 ||
                         stateAt(states, idx).nextMode == 5)
                            ? stateAt(states, idx).startValue
                            : stateAt(states, idx).toValue;
                    stateAt(states, idx).toValue = stateAt(states, idx).nextValue;
                    stateAt(states, idx).rate = stateAt(states, idx).nextRate;
                    stateAt(states, idx).nextValue = 0;
                    stateAt(states, idx).mode = FUN_00A0B7E0(stateAt(states, idx).nextMode);
                }
            }
            else
            {
                t = (time - stateAt(states, idx).startTime) * stateAt(states, idx).rate;
                if (stateAt(states, idx).nextMode != -1 && t >= 1.0)
                {
                    stateAt(states, idx).startTime = time;
                    stateAt(states, idx).started = true;
                    stateAt(states, idx).fromValue =
                        (stateAt(states, idx).nextMode == 3 || stateAt(states, idx).nextMode == 4 ||
                         stateAt(states, idx).nextMode == 5)
                            ? stateAt(states, idx).startValue
                            : stateAt(states, idx).toValue;
                    stateAt(states, idx).toValue = stateAt(states, idx).nextValue;
                    stateAt(states, idx).rate = stateAt(states, idx).nextRate;
                    stateAt(states, idx).nextValue = 0;
                    stateAt(states, idx).mode = FUN_00A0B7E0(stateAt(states, idx).nextMode);
                    t = 0;
                }
                stateAt(states, idx).currentValue =
                    smoothHermite(stateAt(states, idx).fromValue, stateAt(states, idx).toValue, t);
            }
        }
        node.inputOp = stateAt(states, idx).mode;
        node.inputValue = stateAt(states, idx).currentValue;
        int mode = node.inputOp;
        switch (node.nodeType)
        {
        case 1: {
            node.finalValue = 0;
            if (node.links.count > 0)
            {
                float value = applyLinkFn(&node.links.data[0], nodes.data[node.links.data[0].nodeIndex].finalValue);
                if (*updated)
                    node.finalValue = value - stateAt(states, idx).outputValue;
                stateAt(states, idx).outputValue = value;
            }
            break;
        }
        case 2: {
            float value = time;
            switch (mode)
            {
            case 0:
                value = time + node.inputValue;
                break;
            case 1:
                value = time * node.inputValue;
                break;
            case 2:
                value = node.inputValue;
                break;
            }
            node.inputValue = 0;
            node.finalValue = value;
            break;
        }
        default: {
            float value = 0.0f;
            if (node.links.count)
                value = g_fxUnitRange[node.operation];
            float attenuation = 0.0f;
            if (node.links.count > 0)
            {
                FxCompiledFaceGraphNode *sources = nodes.data;
                FxCompiledFaceGraphLink *link = node.links.data;
                unsigned int remaining = node.links.count;
                do
                {
                    FxCompiledFaceGraphNode &source = sources[link->nodeIndex];
                    if (link->linkFnType != 9)
                    {
                        float x = applyLinkFn(link, source.finalValue);
                        switch (node.operation)
                        {
                        case 0:
                            value = x + value;
                            break;
                        case 1:
                            value = x * value;
                            break;
                        }
                    }
                    else
                    {
                        float a = source.oneOverNodeMax * source.finalValue;
                        float b = -source.finalValue * source.oneOverNodeMin;
                        float weight = a >= b ? a : b;
                        float sum = *link->params.data * weight + attenuation;
                        attenuation = 1.0f <= sum ? 1.0f : sum;
                    }
                    ++link;
                } while (--remaining);
            }
            value = node.trackValue + value;
            node.trackValue = 0;
            switch (node.inputOp)
            {
            case 0:
                value = node.inputValue + value;
                break;
            case 1:
                value = node.inputValue * value;
                break;
            case 2:
                value = node.inputValue;
                break;
            }
            node.inputValue = 0;
            value = (1 - attenuation) * value;
            float upper = value <= node.nodeMax ? value : node.nodeMax;
            float clamped = upper >= node.nodeMin ? upper : node.nodeMin;
            node.finalValue = clamped;
            stateAt(states, idx).startValue = clamped;
            break;
        }
        }
        stateAt(states, idx).startValue = node.finalValue;
    }
    *updated = true;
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
