// EC::Cutscene::Actor::ActionPlayAnimation: plays a clip on the actor's model
// and applies its root motion (GAD).
#include "EC/Cutscene/Actor/ActionPlayAnimation.h"
#include "Graphics/IBaseObject.h"
#include "Quaternion.h"
#include "ECBase/ECStaticArray.h"
#include <xmmintrin.h>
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

// FUNCTION: 0x007D10B0
void EC::Cutscene::Actor::ActionPlayAnimation::UndoAppliedGad()
{
    if (appliesGad != 0 && blendsGad == 0 && extendsGadAtEnd == 0)
    {
        Quad local30;
        Quad local40;
        float *pfVar1 = actor->GetStageLocalPosition((float *)&local30);
        *(__m128 *)&local40 = _mm_sub_ps(*(__m128 *)pfVar1, gad.v);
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
