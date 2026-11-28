// EC::Cutscene::Actor::ActionPlayAnimation: plays a clip on the actor's model
// and applies its root motion (GAD).
#include "EC/Cutscene/Actor/ActionPlayAnimation.h"
#include "Graphics/IBaseObject.h"
#include "Quaternion.h"
#include "ECBase/ECStaticArray.h"
#include <xmmintrin.h>
#include <intrin.h>

namespace AnimClip
{
float *__cdecl SampleVectorKeys(float *out, void *keys, unsigned int count, float time);
float *__cdecl SampleRotationKeys(float *out, void *keys, unsigned int count, float time);
} // namespace AnimClip

extern ECBase::ECString g_emptyWString;

typedef EC::Cutscene::Actor::ClipRecord ClipRecord;
template <> void std::vector<ClipRecord>::push_back(const ClipRecord &);

struct __declspec(align(16)) Quad
{
    float x, y, z, w;
};

struct __declspec(align(16)) QuatPair
{
    float x[4];
    float y[4];
};

// FUNCTION: 0x007D10B0
void EC::Cutscene::Actor::ActionPlayAnimation::UndoAppliedGad()
{
    if (appliesGad != 0 && blendsGad == 0 && extendsGadAtEnd == 0)
    {
        Quad local30;
        Quad local40;
        float *pfVar1 = actor->GetStageLocalPosition((float *)&local30);
        *(__m128 *)&local40 = _mm_sub_ps(*(__m128 *)pfVar1, gad);
        actor->SetStagePlace((const Math::Vector4f *)&local40, 0);
        Quaternion product;
        actor->SetStageLocalOrientation(
            *Quaternion::Multiply(&product, *(Quaternion *)actor->GetStageLocalOrientation((float *)&local40),
                                  *appliedGadRotation.Conjugate((Quaternion *)&local30)),
            false);
        ResetAppliedGad();
    }
}

// FUNCTION: 0x007D3C80
void EC::Cutscene::Actor::ActionPlayAnimation::RotateGadDelta(void *vec)
{
    QuatPair b;
    Actor *a = actor;
    if (a->player->henchmanActor == a)
    {
        Vector3 *r = Quaternion::RotateVector((Vector3 *)b.y, (const Quaternion *)a->GetStageLocalOrientation(b.x),
                                              (const Vector3 *)vec);
        *(__m128 *)vec = *(__m128 *)r;
    }
    Vector3 *r2 = Quaternion::RotateVector((Vector3 *)b.x, (const Quaternion *)actor->GetExtendedGadOrientation(b.y),
                                           (const Vector3 *)vec);
    *(__m128 *)vec = *(__m128 *)r2;
}

// FUNCTION: 0x007D92E0
void EC::Cutscene::Actor::ActionPlayAnimation::ApplyGadStep(float tLocal, float weight)
{
    Quad vec;
    unsigned int v = (gadPositionData == 0 || gadPositionListOffset == -1)
                         ? 0
                         : *(unsigned int *)(gadPositionListOffset + gadPositionData);
    _ReadWriteBarrier();
    AnimClip::SampleVectorKeys((float *)&vec, (void *)(gadPositionData + gadPositionListOffset + 4), v >> 2, tLocal);

    unsigned int w = (gadRotationData == 0 || gadRotationListOffset == -1)
                         ? 0
                         : *(unsigned int *)(gadRotationListOffset + gadRotationData);
    Quad rot;
    AnimClip::SampleRotationKeys((float *)&rot,
                                 *(unsigned char *volatile *)&gadRotationData +
                                     *(volatile unsigned int *)&gadRotationListOffset + 4,
                                 w / 5, tLocal);

    RotateGadDelta(&vec);
    if (blendsGad == 0)
    {
        Quad tmp;
        float *p = actor->GetStageLocalPosition((float *)&tmp);
        Quad pos;
        *(__m128 *)&pos = _mm_add_ps(*(__m128 *)p, *(__m128 *)&vec);
        actor->SetStagePlace((const Math::Vector4f *)&pos, 0);
        actor->SetStageLocalOrientation(
            *Quaternion::Multiply((Quaternion *)&pos, *(Quaternion *)actor->GetStageLocalOrientation((float *)&tmp),
                                  *(Quaternion *)&rot),
            false);
        _mm_store_ps((float *)&gad, _mm_load_ps((float *)&vec));
        appliedGadRotation.x = rot.x;
        appliedGadRotation.y = rot.y;
        appliedGadRotation.z = rot.z;
        appliedGadRotation.w = rot.w;
        return;
    }
    actor->AddBlendGad(weight, (float *)&vec, (float *)&rot);
}

// FUNCTION: 0x007D9450
void EC::Cutscene::Actor::ActionPlayAnimation::AddExtendedGadAtEnd(float time)
{
    int positionCount;
    if (gadPositionData != 0 && (int)gadPositionListOffset != -1)
    {
        positionCount = *(int *)(gadPositionData + gadPositionListOffset);
    }
    else
    {
        positionCount = 0;
    }
    int positionStart = positionCount - 3;
    float z = Gff4::ReadFloat((void *volatile &)gadPositionData, gadPositionListOffset + 4 + (positionStart + 2) * 4);
    float y = Gff4::ReadFloat((void *)gadPositionData, gadPositionListOffset + 4 + (positionStart + 1) * 4);
    AxisVector3 position;
    position.x = Gff4::ReadFloat((void *)gadPositionData, gadPositionListOffset + 4 + positionStart * 4);
    position.y = y;
    position.z = z;

    int rotationCount;
    if (gadRotationData != 0 && (int)gadRotationListOffset != -1)
    {
        rotationCount = *(int *)(gadRotationData + gadRotationListOffset);
    }
    else
    {
        rotationCount = 0;
    }
    int rotationStart = rotationCount - 4;
    Quaternion rotation;
    rotation.x = Gff4::ReadFloat((void *volatile &)gadRotationData, gadRotationListOffset + 4 + rotationStart * 4);
    rotation.y = Gff4::ReadFloat((void *)gadRotationData, gadRotationListOffset + 4 + (rotationStart + 1) * 4);
    rotation.z = Gff4::ReadFloat((void *)gadRotationData, gadRotationListOffset + 4 + (rotationStart + 2) * 4);
    rotation.w = Gff4::ReadFloat((void *)gadRotationData, gadRotationListOffset + 4 + (rotationStart + 3) * 4);

    RotateGadDelta(&position);
    float endTime = blendsGad ? time : -1.0f;
    actor->AddExtendedGad(endTime, &position.x, &rotation.x, includeInExtendedGadOrientation);
}

// FUNCTION: 0x007D95C0
EC::Cutscene::Actor::ActionPlayAnimation::~ActionPlayAnimation()
{
    Actor *a = actor;
    a->RemoveAnimation(reinterpret_cast<ECBase::ECString *>(&a->player->blendtreeName), &name28);
}

static __forceinline void AddClip(ECBase::ECDynArray<ClipRecord> &clips, const ClipRecord &record)
{
    if (clips.IndexOf(record) == -1)
        clips.push_back(record);
}

// The emitter times are read as an ECStaticArray<double> (its s_default
// 0x00C38E78 past the end).
static __forceinline double &EmitterTime(FixedArray<double> &times, unsigned int i)
{
    return reinterpret_cast<ECBase::ECStaticArray<double> &>(times).At(i);
}

// FUNCTION: 0x007DB400
void EC::Cutscene::Actor::ActionPlayAnimation::Update(float dt, float tLocal)
{
    ResetAppliedGad();
    float weight = static_cast<float>(EvalCurve(0, tLocal) / 100.0);
    if (weight < 0.0f)
        weight = 0.0f;
    else if (weight > 1.0f)
        weight = 1.0f;

    if (!isOverrideOrAdditive)
        actor->RemoveAnimationsNotCovering(start + tLocal);

    float clipTime = tLocal;
    float duration = stop - start;
    double lastTime = duration - 0.0010000000474974513;
    if (lastTime < clipTime)
    {
        clipTime = lastTime;
        if (clipTime < 0.0f)
            clipTime = 0.0f;
    }

    bool playing = false;
    for (unsigned int i = 0; i < actor->clipRecords.size(); ++i)
    {
        ClipRecord &record = actor->clipRecords[i];
        if (record.name == reinterpret_cast<ECBase::ECString &>(actor->player->blendtreeName) && record.desc == name28)
        {
            playing = true;
            break;
        }
    }
    clipTime = clipTimeScale * clipTime + clipTimeOffset;
    if (sampledTimeScale > 0.0f)
    {
        static const double s_frameSeconds = 0.03333299979567528;
        int frame = static_cast<int>(tLocal / s_frameSeconds);
        float fraction = static_cast<float>(tLocal - s_frameSeconds * frame);
        clipTime = Gff4::ReadFloat(clipTimeSampleData, clipTimeSampleListOffset + 4 + frame * 4);
        float next = Gff4::ReadFloat(clipTimeSampleData, clipTimeSampleListOffset + 8 + frame * 4);
        float sample = (1.0f - fraction) * clipTime + next * fraction;
        clipTime = sampledTimeScale * sample + clipTimeOffset;
    }
    if (playing)
    {
        actor->SetAnimationWeight(&reinterpret_cast<ECBase::ECString &>(actor->player->blendtreeName), &name28, weight);
        actor->SetAnimationTime(&reinterpret_cast<ECBase::ECString &>(actor->player->blendtreeName), &name28, clipTime);
    }
    else
    {
        actor->AddAnimation(&reinterpret_cast<ECBase::ECString &>(actor->player->blendtreeName), &name28, clipTime);
        AddClip(actor->clipRecords, ClipRecord(reinterpret_cast<ECBase::ECString &>(actor->player->blendtreeName),
                                               name28, start, stop, this));
        actor->SetAnimationWeight(&reinterpret_cast<ECBase::ECString &>(actor->player->blendtreeName), &name28, weight);
    }
    actor->ResetModel();
    if (!isOverrideOrAdditive)
        actor->animationWeightSum += weight;
    if (appliesGad)
    {
        if (extendsGadAtEnd && tLocal > (stop - start) - 1e-05)
        {
            if (!extendedGadApplied)
            {
                AddExtendedGadAtEnd(weight);
                extendedGadApplied = true;
            }
        }
        else
        {
            ApplyGadStep(tLocal, weight);
        }
    }
    actor->DispatchMappedCreatureAnimationSounds();
    if (actor->model)
    {
        for (unsigned int i = 0; i < arr70.count; ++i)
        {
            if (clipTime == EmitterTime(arr70, i) ||
                (clipTime - EmitterTime(arr70, i) < dt && clipTime > EmitterTime(arr70, i)))
            {
                ECBase::ECString emitter(i >= arr78.count ? g_emptyWString : arr78.items[i]);
                if (!emitter.empty())
                    actor->model->TriggerEmitterBurst(emitter.c_str());
            }
        }
    }
}
