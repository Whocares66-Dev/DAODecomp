// The original translation unit of the object 0x007D9270..0x007D9660 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "EC/Cutscene/Actor/ActionShake.h"
#include "Conversation.h"
#include "Gff4/TemplateView.h"
#include <xmmintrin.h>

typedef std::vector<float *> NoiseVector;

template <> NoiseVector::vector(size_type);

template <> void NoiseVector::resize(size_type);

template __declspec(noinline) void NoiseVector::_Tidy();

void __cdecl CutsceneShake_MakeNoise(float start, float stop, unsigned int seed, float frequency, int noiseType,
                                     bool correlated, float roughness, float rampIn, float rampOut, float **table,
                                     unsigned int *count);

static __forceinline unsigned char ReadByteById(Gff4::StructReader *r, unsigned id, unsigned char value)
{
    Gff4::TemplateView buf;
    void *f = r->GetTemplateView(&buf)->FindFieldById(id);
    return r->ReadByte(f, &value);
}

static __forceinline unsigned int ReadDwordById(Gff4::StructReader *r, unsigned id, unsigned value)
{
    Gff4::TemplateView buf;
    void *f = r->GetTemplateView(&buf)->FindFieldById(id);
    return r->ReadDword((unsigned *)f, &value);
}

static __forceinline float ReadFloatById(Gff4::StructReader *r, unsigned id, float value)
{
    Gff4::TemplateView buf;
    void *f = r->GetTemplateView(&buf)->FindFieldById(id);
    return r->ReadFloat(f, &value);
}

static __forceinline void AddOffset(Math::Vector4f *dst, __m128 deltaVal)
{
    dst->v = _mm_add_ps(deltaVal, dst->v);
}

static __forceinline void Sample(Math::Vector4f &delta, float *const &yaw, float *const &pitch, float *const &roll,
                                 int idx)
{
    delta.x = yaw[idx];
    delta.y = pitch[idx];
    delta.z = roll[idx];
}

// EC::Cutscene::Actor::ActionPlayAnimation: plays a clip on the actor's model
// and applies its root motion (GAD).
#include "EC/Cutscene/Actor/ActionPlayAnimation.h"
#include "Graphics/IBaseObject.h"
#include "Quaternion.h"
#include "ECBase/ECStaticArray.h"
#include <intrin.h>
#include "CutscenePlayer.h"
#include "Animation/AnimationTree.h"
#include "Animation/AnimationManager.h"
#include "Animation/ModelAnimationTree.h"
#include "Gff4/ImageView.h"
#include "Gff4/BlockRef.h"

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

// From
// src/Conversation/0x007D9270_EC_Cutscene_Actor_ActionShake_ActionShake.cpp
// FUNCTION: 0x007D9270
EC::Cutscene::Actor::ActionShake::~ActionShake()
{
    noiseTables.DeleteAll(false);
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

extern const unsigned int DAT_00AF046C;

static __forceinline void ReplaceExtension(ECBase::ECString &name, const ECBase::ECString &from,
                                           const ECBase::ECString &to)
{
    name.ReplaceAll(const_cast<ECBase::ECString *>(&from), const_cast<ECBase::ECString *>(&to));
}

static __forceinline ECBase::ECString &StringAt(WStringArray &array, unsigned i)
{
    if (i >= array.count)
        return g_emptyWString;
    return array.items[i];
}

static __forceinline void Assign(Gff4::StructReader &item, const Gff4::StructReader &element, double &time)
{
    item.image = element.image;
    time = 0.0;
    item.imageSize = element.imageSize;
    item.typeIndex = element.typeIndex;
    item.dataPtr = element.dataPtr;
}

// The string array's destructor (a jump to Clear), emitted out of line.
// FUNCTION: 0x007CEFB0 WStringArray::~WStringArray
