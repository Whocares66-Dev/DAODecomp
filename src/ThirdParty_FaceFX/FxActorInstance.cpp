#include "OC3Ent/Face/FxActorInstance.h"
#include "OC3Ent/Face/FxActor.h"
#include "OC3Ent/Face/FxClass.h"

namespace OC3Ent
{
namespace Face
{

extern FxClass *DAT_00C4BD50;
extern FxClass *DAT_00C4BDA4;
FxClass *FUN_00A12DC0();

FxObject *Stub_ReturnZero();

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
    return new FxClass("FxActorInstance", 0, DAT_00C4BDA4 ? DAT_00C4BDA4 : (DAT_00C4BDA4 = FUN_00A12DC0()),
                       sizeof(FxActorInstance), Stub_ReturnZero);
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

// FUNCTION: 0x00A0BFC0
FxActorInstance::~FxActorInstance()
{
    if (actor)
        actor->FUN_00A0AC30(this);
}

// FUNCTION: 0x00A0C060
FxClass *FxActorInstance::vf00()
{
    FxClass *type = DAT_00C4BD50;
    if (!type)
        DAT_00C4BD50 = type = FUN_00A0B8A0();
    return type;
}

// FUNCTION: 0x00A0C080
void FxActorInstance::vf04()
{
    FxClass *type = DAT_00C4BD50;
    if (!type)
        DAT_00C4BD50 = type = FUN_00A0B8A0();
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
            actor->FUN_00A0AC30(this);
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
            target->FUN_00A0ABB0(this);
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
FxActorInstance::FxActorInstance(void *target) : actor(0), unk0C(false), unk0D(false), unk44(false)
{
    SetActor(target);
}

} // namespace Face
} // namespace OC3Ent
