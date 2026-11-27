#include "FacialAnimation/FacialAnimationPlayer.h"
#include "OC3Ent/Face/FxActor.h"
#include "OC3Ent/Face/FxActorInstance.h"

using namespace OC3Ent::Face;

static __forceinline bool EqualNames(FxName& name, const FxName& other) {
    if (name.entry)
        return *name.entry == *other.entry;
    name.entry = FxName::NullName.entry;
    return *name.entry == *other.entry;
}

static __forceinline FxAnimGroup* GetGroup(FxActor* actor, unsigned index) {
    unsigned count = actor->animGroups.count;
    FxAnimGroup* group;
    if (index == 0) {
        group = &actor->defaultGroup;
    } else if (index <= count) {
        group = &actor->animGroups.data[index - 1];
    } else {
        index -= count + 1;
        if (!actor->animGroupList.head) {
            actor->animGroupList.head = static_cast<FxAnimGroupNode*>(FxAlloc(sizeof(FxAnimGroupNode)));
            FxAnimGroupNode::Construct(actor->animGroupList.head);
            actor->animGroupList.head->next = actor->animGroupList.head;
            actor->animGroupList.head->prev = actor->animGroupList.head;
        }
        FxAnimGroupNode* node = actor->animGroupList.head->next;
        for (unsigned i = index; i; --i)
            node = node->next;
        group = &node->group;
    }
    return group;
}

static __forceinline FxAnim* FindAnim(FxActor* actor, const FxName& animation, const FxName& group) {
    const unsigned arrayCount = actor->animGroups.count;
    unsigned count = arrayCount;
    if (!actor->animGroupList.head) {
        actor->animGroupList.head = static_cast<FxAnimGroupNode*>(FxAlloc(sizeof(FxAnimGroupNode)));
        FxAnimGroupNode::Construct(actor->animGroupList.head);
        actor->animGroupList.head->next = actor->animGroupList.head;
        actor->animGroupList.head->prev = actor->animGroupList.head;
    }
    FxAnimGroupNode* node = actor->animGroupList.head->next;
    if (!actor->animGroupList.head) {
        actor->animGroupList.head = static_cast<FxAnimGroupNode*>(FxAlloc(sizeof(FxAnimGroupNode)));
        FxAnimGroupNode::Construct(actor->animGroupList.head);
        actor->animGroupList.head->next = actor->animGroupList.head;
        actor->animGroupList.head->prev = actor->animGroupList.head;
    }
    FxAnimGroupNode* end = actor->animGroupList.head;
    unsigned index = 0;
    if (node != end) {
        do {
            FxName& candidate = node->group.name;
            bool same;
            if (candidate.entry) {
                same = *candidate.entry == *group.entry;
            } else {
                candidate.entry = FxName::NullName.entry;
                same = *candidate.entry == *group.entry;
            }
            if (same) {
                count = index + arrayCount + 1;
                goto found;
            }
            node = node->next;
            ++index;
        } while (node != end);
    }
    for (index = 0; index < count; ++index) {
        FxAnimGroup& candidate = actor->animGroups.data[index];
        if (candidate.name == group) {
            count = index + 1;
            goto found;
        }
    }
    if (EqualNames(actor->defaultGroup.name, group)) {
        count = 0;
        goto found;
    }
    return 0;

found:
    index = count;
    if (index == ~0u)
        return 0;
    FxAnimGroup* g = GetGroup(actor, index);
    count = g->anims.count;
    for (index = 0; index < count; ++index) {
        FxAnim& candidate = g->anims.data[index];
        if (candidate.name == animation) {
            if (index != ~0u)
                return &g->anims.data[index];
            break;
        }
    }
    return 0;
}

// FUNCTION: 0x00850BB0
bool FacialAnimation::FacialAnimationPlayer::SeekAnimation(void* groupArg, void* animArg, double time, int level)
{
    const ECBase::ECString& group = *static_cast<const ECBase::ECString*>(groupArg);
    const ECBase::ECString& anim = *static_cast<const ECBase::ECString*>(animArg);
    StopAnimation(true, true);
    if (group.empty() || anim.empty())
        return false;
    soundInstance = 0;
    fadingOut = false;
    looping = false;
    field80 = level;
    animationGroupName = anim;
    animationName = group;
    if (!actorInstance)
        return false;
    FxName groupName(group.ToNarrow().c_str());
    FxName animName(anim.ToNarrow().c_str());
    float position = static_cast<float>(time);
    if (actorInstance->actor) {
        FxAnim* track = FindAnim(actorInstance->actor, animName, groupName);
        if (track) {
            volatile float offset = track->unk18;
            position += offset;
        }
    }
    actorInstance->PlayAnimAt(animName, groupName, position);
    actorInstance->vf10();
    ApplyPose(0.0, 0.0f, false, false);
    actorInstance->vf14();
    return true;
}
