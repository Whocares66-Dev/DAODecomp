#include "FacialAnimation/IFaceAnimatable.h" // verified class header (tools/adopt.py)
#include "FacialAnimation/FacialAnimationPlayer.h"
#include "FacialAnimation/FacialAnimationBlueprint.h"
#include "OC3Ent/Face/FxFaceGraphNodeUserProperty.h"
#include "OC3Ent/Face/FxActor.h"
#include "OC3Ent/Face/FxActorInstance.h"
#include "SoundEventInstance.h"

extern float DAT_00B2B56C;

// The destructor calls the folded vector _Tidy 0x0046C760 out of line
// (docs/compiler_tips.md).
template <> __declspec(noinline) void std::vector<FacialAnimation::FacialAnimationPlayer::PoseEntry>::_Tidy() throw();

namespace
{
template <class T> __forceinline T ReadInput(const volatile T &input)
{
    return input;
}

// BoneArray::At 0x0084E960, inlined at these call sites: out of range returns
// the zeroed s_default.
__forceinline FacialAnimation::FacialAnimationPlayer::PoseEntry *PoseAt(
    FacialAnimation::FacialAnimationPlayer::BoneArray &a, unsigned int i)
{
    if (i < a.size())
        return &a[i];
    return &FacialAnimation::FacialAnimationPlayer::BoneArray::s_default;
}
// The pose entry's vector groups are assigned as units: one At for each side.
__forceinline void Copy3(float *d, const float *s)
{
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
}
__forceinline void Copy4(float *d, const float *s)
{
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
    d[3] = s[3];
}
} // namespace

// From
// src/Animation/0x0084E750_FacialAnimation_FacialAnimationPlayer_SetAnimatable.cpp
// FUNCTION: 0x0084E750
bool FacialAnimation::FacialAnimationPlayer::SetAnimatable(void *animatable, bool bind)
{
    if (this->animatable != 0)
    {
        this->UnbindBones();
    }
    this->animatable = (IFaceAnimatable *)animatable;
    if (bind)
    {
        return this->animatable->SetFacialAnimationPlayer(this);
    }
    return true;
}

// From
// src/Animation/0x0084E780_FacialAnimation_FacialAnimationPlayer_SetPoseStore.cpp
// FUNCTION: 0x0084E780
bool FacialAnimation::FacialAnimationPlayer::SetPoseStore(void *store)
{
    poseStore = store;
    return true;
}

// From
// src/Animation/0x0084E790_FacialAnimation_FacialAnimationPlayer_CancelFadeOut.cpp
// FUNCTION: 0x0084E790
bool FacialAnimation::FacialAnimationPlayer::CancelFadeOut()
{
    this->fadeOutStartTime = -1.0;
    return true;
}

// From
// src/Animation/0x0084E890_FacialAnimation_FacialAnimationPlayer_IsPlaying.cpp
// FUNCTION: 0x0084E890
bool FacialAnimation::FacialAnimationPlayer::IsPlaying()
{
    OC3Ent::Face::FxActorInstance *s = actorInstance;
    if (s == 0)
    {
        return false;
    }
    return s->state != 2;
}

// From
// src/Animation/0x0084E8B0_FacialAnimation_FacialAnimationPlayer_GetAnimDuration.cpp
// FUNCTION: 0x0084E8B0
float FacialAnimation::FacialAnimationPlayer::GetAnimDuration()
{
    OC3Ent::Face::FxActorInstance *h = actorInstance;
    if (h == 0)
    {
        return 0.0f;
    }
    OC3Ent::Face::FxAnim *c = h->anim;
    if (c == 0)
    {
        return 0.0f;
    }
    float r;
    if (*(volatile float *)&c->unk1C > (float)(c->unk1C - c->unk18))
    {
        r = c->unk1C;
    }
    else
    {
        volatile float d = c->unk1C - c->unk18;
        r = d;
    }
    return r;
}

// FUNCTION: 0x0084E960
FacialAnimation::FacialAnimationPlayer::PoseEntry *FacialAnimation::FacialAnimationPlayer::BoneArray::At(unsigned int i)
{
    if (i < size())
        return &(*this)[i];
    return &s_default;
}

// FUNCTION: 0x0084EA30
bool FacialAnimation::FacialAnimationPlayer::BindBone(void *name, void *node, int level)
{
    unsigned int index = blueprint->GetBoneIndex(name);
    if (index == -1)
        return false;
    PoseAt(poses, index)->node = reinterpret_cast<int>(node);
    PoseAt(poses, index)->level = level;
    return true;
}

// FUNCTION: 0x0084EB70
bool FacialAnimation::FacialAnimationPlayer::UnbindBones()
{
    for (unsigned int i = 0; i < poses.size(); ++i)
    {
        PoseAt(poses, i)->node = 0;
        PoseAt(poses, i)->level = 2;
    }
    poseStore = 0;
    return true;
}

// FUNCTION: 0x0084EC40
bool FacialAnimation::FacialAnimationPlayer::StopAnimation(bool fade, bool stopSound)
{
    fadingOut = fade;
    if (!actorInstance || actorInstance->state == 2)
        return false;
    actorInstance->StopAnim();
    fadeOutStartTime = currentTime;
    reinterpret_cast<Math::VectorUA4f *>(&v28)->Math::VectorUA4f::VectorUA4f(&v48);
    reinterpret_cast<Math::VectorUA4f *>(&v38)->Math::VectorUA4f::VectorUA4f(&v58);
    for (unsigned int i = 0; i < poses.size(); ++i)
    {
        Copy3(&PoseAt(poses, i)->fadePositionX, &PoseAt(poses, i)->positionX);
        Copy4(&PoseAt(poses, i)->fadeRotationX, &PoseAt(poses, i)->rotationX);
        Copy3(&PoseAt(poses, i)->fadeScaleX, &PoseAt(poses, i)->scaleX);
    }
    if (soundInstance && stopSound)
        soundInstance->Stop(0);
    soundInstance = 0;
    return true;
}

// FUNCTION: 0x0084EE40
void FacialAnimation::FacialAnimationPlayer::GetMemoryFootprint(int *size, int *unused)
{
    *size += poses.size() * sizeof(PoseEntry) + sizeof(*this);
}

// FUNCTION: 0x0084EEF0
bool FacialAnimation::FacialAnimationPlayer::PlayAnimation(ECBase::ECString *inputName, ECBase::ECString *inputGroup,
                                                           SoundEventInstance *sound, int level, bool loop)
{
    StopAnimation(false, true);

    ECBase::ECString *name = ReadInput(inputName);
    if (!name->size())
        return false;

    ECBase::ECString *group = ReadInput(inputGroup);
    if (group->size())
    {
        soundInstance = sound;
        looping = ReadInput(loop);
        fadingOut = false;
        playLevel = ReadInput(level);
        animationGroupName = *group;
        animationName = *name;

        if (actorInstance)
        {
            OC3Ent::Face::FxName faceAnimation(name->ToNarrow().c_str());
            OC3Ent::Face::FxName faceGroup(group->ToNarrow().c_str());
            return actorInstance->PlayAnim(faceGroup, faceAnimation, false);
        }
    }
    return false;
}

// FUNCTION: 0x008509A0
FacialAnimation::FacialAnimationPlayer::FacialAnimationPlayer()
    : blueprint(0), animatable(0), soundInstance(0), poses(0), poseStore(0), fadeOutStartTime(-1.0), currentTime(0.0),
      looping(false), fadingOut(false), playLevel(2)
{
    actorInstance = 0;
    reinterpret_cast<Math::VectorUA4f *>(&v28)->Set(0.0f, 0.0f, 0.0f, 0.0f);
    reinterpret_cast<Math::VectorUA4f *>(&v38)->Set(0.0f, 0.0f, 0.0f, 0.0f);
    reinterpret_cast<Math::VectorUA4f *>(&v48)->Set(0.0f, 0.0f, 0.0f, 0.0f);
    reinterpret_cast<Math::VectorUA4f *>(&v58)->Set(0.0f, 0.0f, 0.0f, 0.0f);
}

// FUNCTION: 0x00850AE0
int *FacialAnimation::FacialAnimationPlayer::GetString_BC()
{
    return (int *)(&unkBC);
}

// FUNCTION: 0x00850AF0
FacialAnimation::FacialAnimationPlayer::~FacialAnimationPlayer()
{
    delete actorInstance;
    poses.Clear(false);
}

using namespace OC3Ent::Face;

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
        FxAnimGroup &candidate = actor->animGroups.data[index];
        if (candidate.name == group)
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
        FxAnim &candidate = g->anims.data[index];
        if (candidate.name == animation)
        {
            if (index != ~0u)
                return &g->anims.data[index];
            break;
        }
    }
    return 0;
}

// FUNCTION: 0x00850BB0
bool FacialAnimation::FacialAnimationPlayer::SeekAnimation(void *groupArg, void *animArg, double time, int level)
{
    const ECBase::ECString &group = *static_cast<const ECBase::ECString *>(groupArg);
    const ECBase::ECString &anim = *static_cast<const ECBase::ECString *>(animArg);
    StopAnimation(true, true);
    if (group.empty() || anim.empty())
        return false;
    soundInstance = 0;
    fadingOut = false;
    looping = false;
    playLevel = level;
    animationGroupName = anim;
    animationName = group;
    if (!actorInstance)
        return false;
    FxName groupName(group.ToNarrow().c_str());
    FxName animName(anim.ToNarrow().c_str());
    float position = static_cast<float>(time);
    if (actorInstance->actor)
    {
        FxAnim *track = FindAnim(actorInstance->actor, animName, groupName);
        if (track)
        {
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

// FUNCTION: 0x00850FB0
bool FacialAnimation::FacialAnimationPlayer::Update(double now, unsigned char flag)
{
    if (animatable == 0)
    {
        return false;
    }
    currentTime = now;
    float weight = 0;
    if (fadeOutStartTime >= 0.0)
    {
        float delta = (float)(now - fadeOutStartTime);
        if (delta > 0 && delta < DAT_00B2B56C)
        {
            weight = (float)(1.0 - delta * 0.5);
        }
    }
    if (fadingOut)
    {
        if (animatable->MarkDirtyIfShown())
        {
            ApplyPose(0.0, weight, true, false);
        }
        fadingOut = false;
        return true;
    }
    bool bVar5 = false;
    if (actorInstance == 0)
    {
        return false;
    }
    bool bVar12 = actorInstance->state != 2;
    if (bVar12 || actorInstance->unk0D)
    {
        float delta = -1.0f;
        if (!flag && soundInstance != 0 && bVar12)
        {
            unsigned long long position;
            if (soundInstance->GetPlaybackPositionMs(&position))
            {
                delta = (float)(position * 0.0010000000474974513);
            }
        }
        int r = actorInstance->Tick(now, delta);
        if (r == 2)
        {
            if (looping)
            {
                bVar5 = true;
            }
        }
        else if (r == 0 && soundInstance != 0 && bVar12)
        {
            soundInstance->Start(0, false);
        }
        actorInstance->vf10();
        ApplyPose(now, weight, false, r == 2);
        actorInstance->vf14();
        if (bVar5)
        {
            if (soundInstance != 0)
            {
                soundInstance->Stop(false);
            }
            OC3Ent::Face::FxName animFx(animationName.ToNarrow().c_str());
            OC3Ent::Face::FxName groupFx(animationGroupName.ToNarrow().c_str());
            return actorInstance->PlayAnim(groupFx, animFx, false);
        }
    }
    else if (weight > 0)
    {
        ApplyPose(now, weight, true, false);
    }
    return true;
}

static __forceinline OC3Ent::Face::FxActor *BlueprintActor(const FacialAnimation::FacialAnimationBlueprint *blueprint)
{
    return blueprint->actor;
}

static __forceinline OC3Ent::Face::FxCompiledFaceGraphNode &GraphNode(OC3Ent::Face::FxActor *actor, unsigned i)
{
    return actor->compiled.nodes.data[i];
}
static __forceinline const char *PropertyText(OC3Ent::Face::FxFaceGraphNodeUserProperty &p)
{
    return p.strings.data[0].GetData();
}
namespace FacialAnimation
{
OC3Ent::Face::FxActorInstance *CreateFxActorInstance(OC3Ent::Face::FxActor *actor);

// FUNCTION: 0x008512E0
FacialAnimationPlayer *FacialAnimationPlayer::Create(FacialAnimationBlueprint *blueprint)
{
    using namespace OC3Ent::Face;
    FacialAnimationPlayer *player = new FacialAnimationPlayer;
    if (!player)
        return 0;
    player->blueprint = blueprint;
    player->actorInstance = CreateFxActorInstance(BlueprintActor(blueprint));
    if (!player->actorInstance)
    {
        delete player;
        return 0;
    }
    player->poses.Resize(blueprint->vf0C());
    player->UnbindBones();
    FxActor *actor = BlueprintActor(blueprint);
    for (unsigned i = 0; i < actor->compiled.nodes.count; ++i)
    {
        if (GraphNode(actor, i).nodeType == 8)
        {
            player->unkBC = PropertyText(GraphNode(actor, i).properties.data[0]);
            player->poseStoreKey = PropertyText(GraphNode(actor, i).properties.data[1]);
            break;
        }
    }
    return player;
}
} // namespace FacialAnimation
