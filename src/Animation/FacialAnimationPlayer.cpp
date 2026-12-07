// The original translation unit of the object 0x0084E750..0x008514F0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/AnimationPCH.h"
#include "FacialAnimation/FacialAnimationPlayer.h"
#include "FacialAnimation/IFaceAnimatable.h"
#include "FacialAnimation/FacialAnimationBlueprint.h"
#include "OC3Ent/Face/FxActor.h"
#include "SoundEventInstance.h"
#include "FacialAnimation/IFaceAnimatableNode.h"
#include "Quaternion.h"

namespace
{
template <class T> __forceinline T ReadInput(const volatile T &input)
{
    return input;
}

// BoneArray::At 0x0084E960, inlined at these call sites: out of range returns
// the zeroed s_default.
__forceinline FacialAnimation::FacialAnimationPlayer::PoseEntry *PoseAt(
    ECBase::ECDynArray<FacialAnimation::FacialAnimationPlayer::PoseEntry> &a, unsigned int i)
{
    if (i < a.size())
        return &static_cast<std::vector<FacialAnimation::FacialAnimationPlayer::PoseEntry> &>(a)[i];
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

// From src/Animation/0x0084E7A0_FacialAnimation_CreateFxActorInstance.cpp

namespace FacialAnimation
{
OC3Ent::Face::FxActorInstance *__cdecl CreateFxActorInstance(OC3Ent::Face::FxActor *actor);

}

// FUNCTION: 0x0084E7A0
OC3Ent::Face::FxActorInstance *__cdecl FacialAnimation::CreateFxActorInstance(OC3Ent::Face::FxActor *actor)
{
    return new OC3Ent::Face::FxActorInstance(actor);
}

// FUNCTION: 0x00AD3B60 `dynamic initializer for 'FacialAnimation::FacialAnimationPlayer::BoneArray::s_default''
// FUNCTION: 0x00AD8BF0 `dynamic atexit destructor for 'FacialAnimation::FacialAnimationPlayer::BoneArray::s_default''
FacialAnimation::FacialAnimationPlayer::PoseEntry FacialAnimation::FacialAnimationPlayer::BoneArray::s_default;

// FUNCTION: 0x0084E810 std::vector<FacialAnimation::FacialAnimationPlayer::PoseEntry>::size
template std::vector<FacialAnimation::FacialAnimationPlayer::PoseEntry>::size_type std::vector<
    FacialAnimation::FacialAnimationPlayer::PoseEntry>::size() const;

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
    if (*(volatile float *)&c->endTime > (float)(c->endTime - c->startTime))
    {
        r = c->endTime;
    }
    else
    {
        volatile float d = c->endTime - c->startTime;
        r = d;
    }
    return r;
}

// FaceFX's anim group list node (SDK header code): emitted by this object; FaceFX.lib's FxActor and
// FxActorInstance call this copy too.
// FUNCTION: 0x0084E900
void __cdecl OC3Ent::Face::FxAnimGroupNode::Construct(void *node)
{
    new (node) FxAnimGroupNode();
}

// FUNCTION: 0x0084E960
FacialAnimation::FacialAnimationPlayer::PoseEntry *FacialAnimation::FacialAnimationPlayer::BoneArray::At(unsigned int i)
{
    if (i < size())
        return &std::vector<PoseEntry>::operator[](i);
    return &s_default;
}

typedef std::vector<FacialAnimation::FacialAnimationPlayer::PoseEntry> PoseEntries;

// The range erase at 0x0084F140 uses the element assignment operator.
// FUNCTION: 0x0084E9A0 FacialAnimation::FacialAnimationPlayer::PoseEntry::operator=
template PoseEntries::iterator PoseEntries::erase(PoseEntries::iterator, PoseEntries::iterator);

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

static __forceinline void CopyWeights(Math::VectorUA4f &dst, const Math::VectorUA4f &src)
{
    dst.Math::VectorUA4f::VectorUA4f(&src);
}

// The player stores the snapshot in the four-float member used by StopAnimation.
template <class T> static __forceinline void CopyWeights(Math::Float4 &dst, const T &src)
{
    reinterpret_cast<Math::VectorUA4f *>(&dst)->Math::VectorUA4f::VectorUA4f(&src);
}

// FUNCTION: 0x0084EC40
bool FacialAnimation::FacialAnimationPlayer::StopAnimation(bool fade, bool stopSound)
{
    fadingOut = fade;
    if (!actorInstance || actorInstance->state == 2)
        return false;
    actorInstance->StopAnim();
    fadeOutStartTime = currentTime;
    CopyWeights(v28, v48);
    CopyWeights(v38, v58);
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

using namespace OC3Ent::Face;

typedef ECBase::ECDynArray<Math::VectorUA4f> PoseWeights;

static __forceinline float FxSqr(float x)
{
    return (float)((double)x * (double)x);
}

static __forceinline float FxAcos(float x)
{
    return acosf(x);
}

static __forceinline float FxSin(float x)
{
    return (float)sin((double)x);
}

// Flips from to the hemisphere of to, so the blend takes the shorter arc.
static __forceinline void MakeClosest(FxQuat &from, const FxQuat &to)
{
    float sx = from.x - to.x;
    float sy = from.y - to.y;
    float sz = from.z - to.z;
    float sw = from.w - to.w;
    float ax = from.x + to.x;
    float ay = from.y + to.y;
    float az = from.z + to.z;
    float aw = from.w + to.w;
    float subSq = FxSqr(sx) + FxSqr(sy) + FxSqr(sz) + FxSqr(sw);
    float addSq = FxSqr(ax) + FxSqr(ay) + FxSqr(az) + FxSqr(aw);
    if (subSq > addSq)
    {
        from.w = -from.w;
        from.x = -from.x;
        from.y = -from.y;
        from.z = -from.z;
    }
}

static __forceinline FxQuat Slerp(const FxQuat &from, const FxQuat &to, float t)
{
    FxQuat result;
    float cosOmega = from.x * to.x + from.y * to.y + from.z * to.z + from.w * to.w;
    if (cosOmega > 0.55f)
    {
        float s = 1.0f - t;
        result.w = to.w * t + s * from.w;
        result.x = t * to.x + s * from.x;
        result.y = t * to.y + s * from.y;
        result.z = t * to.z + s * from.z;
    }
    else
    {
        float omega = FxAcos(cosOmega);
        float invSin = 1.0f / FxSin(omega);
        float s0 = FxSin((1.0f - t) * omega) * invSin;
        float s1 = FxSin(t * omega) * invSin;
        result.w = s1 * to.w + s0 * from.w;
        result.x = s1 * to.x + s0 * from.x;
        result.y = s1 * to.y + s0 * from.y;
        result.z = s1 * to.z + s0 * from.z;
    }
    return result;
}

static __forceinline void BlendBonePoses(FxActor *actor, unsigned int weightCount,
                                         const FxMasterBoneListEntry *masterBone, const FxMasterBonePose *poseData,
                                         const FxMasterBonePose *weightData, FxVec3 &pos, FxQuat &rot, FxQuat &refRot,
                                         FxVec3 &scale)
{
    FxCompiledFaceGraphNode *nodes = actor->compiled.nodes.data;
    unsigned j = 0;
    for (unsigned k = 0; k < weightCount; ++k)
    {
        const FxMasterBonePose *target = &poseData[j];
        const unsigned index = weightData[j].index;
        float boneWeight = nodes[index].finalValue;
        if (!FxRealEquality(boneWeight, 0.0))
        {
            pos += target->bone.position * boneWeight;

            MakeClosest(refRot, target->bone.rotation);
            rot *= masterBone->inverseRotation * Slerp(refRot, target->bone.rotation, boneWeight);

            scale += target->bone.scale * boneWeight;
        }
        ++j;
    }
}

// FaceFX is z-up and w-first; the engine swaps y/z and negates w.
static __forceinline void ToEngineRotation(Quaternion &out, const FxQuat &in)
{
    out.x = in.x;
    out.y = in.z;
    out.z = in.y;
    out.w = -in.w;
}

static __forceinline void ToEngineScale(Math::Vector4f &out, const FxVec3 &in)
{
    out.x = in.x;
    out.y = in.z;
    out.z = in.y;
}

// NONMATCHING: 440 bytes differ; x87 operand order/st(i) slots in the quaternion math, SIB base/index swap at +0x102
// FUNCTION: 0x0084F550
void FacialAnimation::FacialAnimationPlayer::ApplyPose(double time, float weight, bool resetPose, bool saveFadeStart)
{
    if (animatable->MarkDirtyIfShown())
    {
        if (poseStore != 0)
        {
            PoseWeights *weights = reinterpret_cast<PoseWeights *>(
                static_cast<IFaceAnimatableNode *>(poseStore)->GetOrCreateVector4ArrayParameter(poseStoreKey));
            if (weights != 0)
            {
                if (weights->size() < 2)
                {
                    weights->Resize(2, Math::VectorUA4f(Math::Float4::Zero()));
                    weights = static_cast<PoseWeights *>(
                        static_cast<IFaceAnimatableNode *>(poseStore)->SetVector4ArrayParameter(&poseStoreKey,
                                                                                                weights));
                }
                if (resetPose)
                {
                    static_cast<Math::VectorUA4f *>(weights->GetAt(0))->Set(0.0f, 0.0f, 0.0f, 0.0f);
                    static_cast<Math::VectorUA4f *>(weights->GetAt(1))->Set(0.0f, 0.0f, 0.0f, 0.0f);
                }
                else
                {
                    FxCompiledFaceGraph *compiled = &actorInstance->actor->compiled;
                    unsigned int nodeCount = compiled->nodes.count;
                    for (unsigned int i = 0; i < nodeCount; ++i)
                    {
                        if (compiled->nodes.data[i].nodeType == 8)
                        {
                            int channel = static_cast<int>(compiled->nodes.data[i].properties.data[2].integerProperty);
                            div_t d = div(channel, 4);
                            switch (d.rem)
                            {
                            case 0: {
                                FxCompiledFaceGraphNode *n = &compiled->nodes.data[i];
                                Math::VectorUA4f *dst = static_cast<Math::VectorUA4f *>(weights->GetAt(d.quot));
                                dst->x = n->finalValue;
                                break;
                            }
                            case 1: {
                                FxCompiledFaceGraphNode *n = &compiled->nodes.data[i];
                                Math::VectorUA4f *dst = static_cast<Math::VectorUA4f *>(weights->GetAt(d.quot));
                                dst->y = n->finalValue;
                                break;
                            }
                            case 2: {
                                FxCompiledFaceGraphNode *n = &compiled->nodes.data[i];
                                Math::VectorUA4f *dst = static_cast<Math::VectorUA4f *>(weights->GetAt(d.quot));
                                dst->z = n->finalValue;
                                break;
                            }
                            case 3: {
                                FxCompiledFaceGraphNode *n = &compiled->nodes.data[i];
                                Math::VectorUA4f *dst = static_cast<Math::VectorUA4f *>(weights->GetAt(d.quot));
                                dst->w = n->finalValue;
                                break;
                            }
                            }
                        }
                    }
                }
                if (weight > 0.0f)
                {
                    CopyWeights((*weights)[0],
                                Math::VectorUA4f(v28.x * weight + (*weights)[0].x, v28.y * weight + (*weights)[0].y,
                                                 v28.z * weight + (*weights)[0].z, (*weights)[0].w + v28.w * weight));

                    CopyWeights((*weights)[1],
                                Math::VectorUA4f(v38.x * weight + (*weights)[1].x, v38.y * weight + (*weights)[1].y,
                                                 v38.z * weight + (*weights)[1].z, (*weights)[1].w + v38.w * weight));
                }
                CopyWeights(v48, (*weights)[0]);
                CopyWeights(v58, (*weights)[1]);
                if (saveFadeStart)
                {
                    CopyWeights(v28, (*weights)[0]);
                    CopyWeights(v38, (*weights)[1]);
                }
            }
        }

        for (unsigned int i = 0; i < poses.size(); ++i)
        {
            IFaceAnimatableNode *node = reinterpret_cast<IFaceAnimatableNode *>(PoseAt(poses, i)->node);
            if (node != 0 && PoseAt(poses, i)->level >= playLevel)
            {
                const FxBone &reference = actorInstance->GetActor()->bones.GetRefBone(i);
                FxVec3 pos;
                FxQuat rot;
                FxVec3 scale;
                if (resetPose)
                {
                    pos = reference.position;
                    rot = reference.rotation;
                    FxActor *resetActor = actorInstance->actor;
                    scale = resetActor->bones.GetRefBone(i).scale;
                }
                else
                {
                    FxActor *actor = actorInstance->actor;
                    const FxMasterBoneListEntry *masterBone = &actor->bones.bones[i];
                    pos = masterBone->bone.position;
                    scale = masterBone->bone.scale;
                    rot = masterBone->bone.rotation;
                    FxQuat refRot = rot;
                    unsigned int weightCount = masterBone->poses.count;
                    if (0 < weightCount)
                    {
                        BlendBonePoses(actor, weightCount, masterBone, masterBone->poses.data, masterBone->poses.data,
                                       pos, rot, refRot, scale);
                    }
                    rot.Normalize();
                }

                rot *= reference.rotation.GetInverse();

                // Convert the reference-relative transform to engine axes and metres.
                __declspec(align(16)) Quaternion rotation;
                ToEngineRotation(rotation, rot);

                Math::Vector4f position((float)((pos.x - reference.position.x) / 100.0),
                                        (float)((pos.z - reference.position.z) / 100.0),
                                        (float)((pos.y - reference.position.y) / 100.0));
                Math::Vector4f scaling;
                ToEngineScale(scaling, scale);

                if (weight > 0.0f && PoseAt(poses, i)->level >= fadeOutLevel)
                {
                    Math::Vector4f fadePos;
                    reinterpret_cast<Vector3 *>(&fadePos)->CopyXYZ(
                        &reinterpret_cast<BoneArray &>(poses).At(i)->fadePositionX);
                    Math::Vector4f scaledPos(fadePos.x * weight, fadePos.y * weight, fadePos.z * weight);
                    position.v = _mm_add_ps(position.v, scaledPos.v);

                    Quaternion slerpOut;
                    Quaternion mulOut;
                    Quaternion *q = Quaternion::Multiply(
                        &mulOut, rotation,
                        *Quaternion::Slerp(&slerpOut, reinterpret_cast<const Quaternion *>(Math::VectorUA4f::UnitW()),
                                           reinterpret_cast<const Quaternion *>(
                                               &reinterpret_cast<BoneArray &>(poses).At(i)->fadeRotationX),
                                           weight));
                    rotation = *q;

                    Math::Vector4f fadeScale;
                    float *fs = &reinterpret_cast<BoneArray &>(poses).At(i)->fadeScaleX;
                    reinterpret_cast<Vector3 *>(&fadeScale)->CopyXYZ(fs);
                    Math::Vector4f scaledScale(fadeScale.x * weight, fadeScale.y * weight, fadeScale.z * weight);
                    scaling.v = _mm_add_ps(scaling.v, scaledScale.v);
                }

                node->SetFaceFXTransform(&rotation.x, &position.x, reinterpret_cast<int>(&scaling));

                PoseEntry &pPos = *PoseAt(poses, i);
                pPos.positionX = position.x;
                pPos.positionY = position.y;
                pPos.positionZ = position.z;

                PoseEntry &pRot = *PoseAt(poses, i);
                pRot.rotationX = rotation.x;
                pRot.rotationY = rotation.y;
                pRot.rotationZ = rotation.z;
                pRot.rotationW = rotation.w;

                PoseEntry &pScale = *PoseAt(poses, i);
                pScale.scaleX = scaling.x;
                pScale.scaleY = scaling.y;
                pScale.scaleZ = scaling.z;

                if (saveFadeStart)
                {
                    PoseEntry &sPos = *PoseAt(poses, i);
                    sPos.fadePositionX = position.x;
                    sPos.fadePositionY = position.y;
                    sPos.fadePositionZ = position.z;

                    PoseEntry &sRot = *PoseAt(poses, i);
                    sRot.fadeRotationX = rotation.x;
                    sRot.fadeRotationY = rotation.y;
                    sRot.fadeRotationZ = rotation.z;
                    sRot.fadeRotationW = rotation.w;

                    PoseEntry &sScale = *PoseAt(poses, i);
                    sScale.fadeScaleX = scaling.x;
                    sScale.fadeScaleY = scaling.y;
                    sScale.fadeScaleZ = scaling.z;
                }
            }
        }
    }

    if (saveFadeStart)
    {
        double fadeTime = time;
        fadeOutStartTime = fadeTime;
        int level = playLevel;
        fadeOutLevel = level;
    }
}

template <> inline ECBase::ECDynArray<FacialAnimation::FacialAnimationPlayer::PoseEntry>::ECDynArray(unsigned int)
{
}

static inline void ResizePoseEntries(std::vector<FacialAnimation::FacialAnimationPlayer::PoseEntry> &poses,
                                     unsigned int count);

// FUNCTION: 0x008507C0
FacialAnimation::FacialAnimationPlayer::PoseVector::PoseVector(unsigned int count)
{
    if (count > 0)
    {
        ResizePoseEntries(*this, count);
    }
}

// FUNCTION: 0x00850850
void FacialAnimation::FacialAnimationPlayer::PoseVector::Resize(unsigned int count)
{
    ResizePoseEntries(*this, count);
}

// FUNCTION: 0x00850890
void FacialAnimation::FacialAnimationPlayer::PoseVector::Clear(bool release)
{
    if (release)
    {
        clear();
        std::vector<PoseEntry>().swap(*this);
    }
    else if (size() != 0)
    {
        resize(0, PoseEntry());
    }
}

static __forceinline Math::VectorUA4f *AsVectorUA4f(Math::Float4 &v)
{
    return reinterpret_cast<Math::VectorUA4f *>(&v);
}

// FUNCTION: 0x008509A0
FacialAnimation::FacialAnimationPlayer::FacialAnimationPlayer()
    : blueprint(0), animatable(0), soundInstance(0), poses(0), poseStore(0), fadeOutStartTime(-1.0), currentTime(0.0),
      looping(false), fadingOut(false), playLevel(2)
{
    actorInstance = 0;
    AsVectorUA4f(v28)->Set(0.0f, 0.0f, 0.0f, 0.0f);
    AsVectorUA4f(v38)->Set(0.0f, 0.0f, 0.0f, 0.0f);
    AsVectorUA4f(v48)->Set(0.0f, 0.0f, 0.0f, 0.0f);
    AsVectorUA4f(v58)->Set(0.0f, 0.0f, 0.0f, 0.0f);
}

// FUNCTION: 0x00850AE0
inline int *FacialAnimation::FacialAnimationPlayer::GetString_BC()
{
    return (int *)(&poseRootName);
}

#pragma inline_depth(1)
// FUNCTION: 0x00850AF0
FacialAnimation::FacialAnimationPlayer::~FacialAnimationPlayer()
{
    delete actorInstance;
    poses.Clear(false);
}
#pragma inline_depth()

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
bool FacialAnimation::FacialAnimationPlayer::SeekAnimation(void *animArg, void *groupArg, double time, int level)
{
    const ECBase::ECString &anim = *static_cast<const ECBase::ECString *>(animArg);
    const ECBase::ECString &group = *static_cast<const ECBase::ECString *>(groupArg);
    StopAnimation(true, true);
    if (anim.empty() || group.empty())
        return false;
    soundInstance = 0;
    fadingOut = false;
    looping = false;
    playLevel = level;
    animationGroupName = group;
    animationName = anim;
    if (!actorInstance)
        return false;
    FxName animName(anim.ToNarrow().c_str());
    FxName groupName(group.ToNarrow().c_str());
    float position = static_cast<float>(time);
    if (actorInstance->actor)
    {
        FxAnim *track = FindAnim(actorInstance->actor, groupName, animName);
        if (track)
        {
            volatile float offset = track->startTime;
            position += offset;
        }
    }
    actorInstance->PlayAnimAt(groupName, animName, position);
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
        if (delta > 0 && delta < 2.0f)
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
    if (bVar12 || actorInstance->forceTick)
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
            player->poseRootName = PropertyText(GraphNode(actor, i).properties.data[0]);
            player->poseStoreKey = PropertyText(GraphNode(actor, i).properties.data[1]);
            break;
        }
    }
    return player;
}

} // namespace FacialAnimation

static inline void ResizePoseEntries(std::vector<FacialAnimation::FacialAnimationPlayer::PoseEntry> &poses,
                                     unsigned int count)
{
    poses.resize(count, FacialAnimation::FacialAnimationPlayer::PoseEntry());
}
