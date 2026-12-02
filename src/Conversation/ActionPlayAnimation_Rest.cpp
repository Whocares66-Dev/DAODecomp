// The original translation unit of the object 0x007DAD20..0x007DBA50 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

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

template __declspec(noinline) void std::vector<ClipRecord>::push_back(const ClipRecord &);

struct __declspec(align(16)) Quad
{
    float x, y, z, w;
};

struct __declspec(align(16)) QuatPair
{
    float x[4];
    float y[4];
};

#include "EC/Cutscene/Actor/ActionLinkToActor.h"

namespace std
{
template <> void list<void *>::push_back(void *const &);

}

// Proven Actor fields used by this action; the shared owner is still partial.
struct ActorLinkFields
{
    int pad0[0xe0 / 4];
    Math::Vector4f originPos;
    Quaternion originOri;
    int unk100[8];
    unsigned char flag120;
    unsigned char pad121[15];
    Math::Vector4f clipTravelPosition;
    Quaternion clipTravelOrientation;
};

__forceinline void *operator new(unsigned int, Quaternion *p)
{
    return p;
}

extern CRules *g_rules;

#include "GraphicsStructures/CrustHookMap.h"

typedef std::vector<void *> HookList;

template <> HookList::const_iterator HookList::begin() const;

template <> HookList::const_reference HookList::const_iterator::operator*() const;

namespace EC
{
namespace Cutscene
{
class Actor::HookItem
{
  public:
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual ECBase::ECString *GetName();
};

class Actor::ModelHandle
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual int vf10(void *a);
    virtual void vf14(void *a);
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual int vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual ModelHandle *vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual int vf68();
    virtual void *vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9C();
    virtual void vfA0();
    virtual void vfA4();
    virtual void vfA8();
    virtual void vfAC();
    virtual void vfB0();
    virtual void vfB4();
    virtual void vfB8();
    virtual void vfBC();
    virtual void vfC0();
    virtual void vfC4();
    virtual void vfC8();
    virtual void vfCC();
    virtual void vfD0();
    virtual void vfD4();
    virtual void vfD8();
    virtual void vfDC();
    virtual void vfE0();
    virtual void vfE4();
    virtual void vfE8();
    virtual void vfEC();
    virtual void vfF0(ModelHandle *b, ModelHandle *c, int x, const Math::Vector4f *position,
                      const Quaternion *orientation);
    virtual void vfF4();
    virtual void vfF8(void *h);
};

} // namespace Cutscene

} // namespace EC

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

// FUNCTION: 0x007DAD20
EC::Cutscene::Actor::ActionPlayAnimation::ActionPlayAnimation(Gff4::StructReader *reader, Actor *owner)
    : Action(reader, owner), isOverrideOrAdditive(0), sampledTimeScale(0.0f), arr70(0), arr78(0),
      extendedGadApplied(false), gad(0.0f, 0.0f, 0.0f)
{
    union {
        double time;
        const wchar_t *name;
        unsigned ref[2];
    } fallback;
    Gff4::ImageView image;
    Gff4::ListReader list;
    appliedGadRotation.x = 0.0f;
    appliedGadRotation.y = 0.0f;
    appliedGadRotation.z = 0.0f;
    appliedGadRotation.w = 1.0f;
    {
        const wchar_t *s = 0;
        gadPositionData = 0;
        gadPositionListOffset = (unsigned int)-1;
        gadRotationData = 0;
        gadRotationListOffset = (unsigned int)-1;
        clipTimeSampleData = 0;
        clipTimeSampleListOffset = -1;
        void *field = reader->GetTemplateView().FindFieldById(0x1518);
        name28.Assign(static_cast<const wchar_t *>(reader->ReadStringPtr(field, &s)));
    }
    {
        float f = 0.0f;
        void *field = reader->GetTemplateView().FindFieldById(0x151a);
        clipTimeScale = reader->ReadFloat(field, &f);
    }
    {
        float f = 0.0f;
        void *field = reader->GetTemplateView().FindFieldById(0x151b);
        clipTimeOffset = reader->ReadFloat(field, &f);
    }
    {
        float f = 0.0f;
        void *field = reader->GetTemplateView().FindFieldById(0x151f);
        sampledTimeScale = reader->ReadFloat(field, &f);
    }
    {
        unsigned *t = fallback.ref;
        void *field = reader->GetTemplateView().FindFieldById(0x1520);
        reader->MakeListReader(t, field);
        gadPositionData = reinterpret_cast<unsigned char *>(t[0]);
        gadPositionListOffset = t[1];
    }
    {
        unsigned *t = fallback.ref;
        void *field = reader->GetTemplateView().FindFieldById(0x1521);
        reader->MakeListReader(t, field);
        gadRotationData = reinterpret_cast<unsigned char *>(t[0]);
        gadRotationListOffset = t[1];
    }
    {
        unsigned *t = fallback.ref;
        void *field = reader->GetTemplateView().FindFieldById(0x1524);
        reader->MakeListReader(t, field);
        clipTimeSampleData = reinterpret_cast<void *>(t[0]);
        clipTimeSampleListOffset = static_cast<int>(t[1]);
    }
    {
        unsigned char b = 0;
        void *field = reader->GetTemplateView().FindFieldById(0x151d);
        appliesGad = reader->ReadByte(field, &b) != 0;
    }
    {
        unsigned char b = 0;
        void *field = reader->GetTemplateView().FindFieldById(0x1522);
        blendsGad = reader->ReadByte(field, &b) != 0;
    }
    {
        unsigned char b = 0;
        void *field = reader->GetTemplateView().FindFieldById(0x1523);
        extendsGadAtEnd = reader->ReadByte(field, &b) != 0;
    }
    {
        unsigned char b = 0;
        void *field = reader->GetTemplateView().FindFieldById(0x1525);
        includeInExtendedGadOrientation = reader->ReadByte(field, &b) != 0;
    }
    if (appliesGad && sampledTimeScale > 0.0f)
        sampledTimeScale = 0.0f;
    Multithreading::SynchSafePointer<Animation::AnimationTree> tree = Animation::AnimationManager::Get()->GetTree(
        reinterpret_cast<const ECBase::ECString &>(actor->player->blendtree));
    if (tree.target)
    {
        int node = reinterpret_cast<Animation::ModelAnimationTree *>(tree.Get())->FindEntryIndex(name28.c_str());
        if (node != -1)
            name44.Assign(static_cast<const wchar_t *>(tree.Get()->GetNodeClipName(node)));
    }
    isOverrideOrAdditive = (Animation::AnimationManager::Get()->IsOverride(name44) ||
                            Animation::AnimationManager::Get()->IsAdditive(name44))
                               ? 1
                               : 0;
    ++actor->playAnimationCount;
    if (!name44.empty())
    {
        ECBase::ECString path(name44);
        ReplaceExtension(path, L".ani", L".evt");
        Resources resource = Resources::Find(path, DAT_00AF046C);
        if (resource.resource)
        {
            unsigned size = resource.Size();
            image.data = resource.Data();
            image.size = size;
            if (image.IsValid())
            {
                Gff4::StructReader root;
                image.GetRootStructReader(&root);
                root.ReadListById(&list, 0xfb4);
                if (list.first)
                {
                    arr70.Resize(*list.first);
                    arr78.Resize(list.first ? *list.first : 0);
                    for (unsigned i = 0; i < (list.first ? *list.first : 0); ++i)
                    {
                        Gff4::StructReader item;
                        Assign(item, list.GetStructElement(i), fallback.time);
                        void *time = item.GetTemplateView().GetFieldByIndex(0);
                        double value = item.ReadDouble(time, &fallback.time);
                        EmitterTime(arr70, i) = value;
                        fallback.name = 0;
                        void *emitter = item.GetTemplateView().GetFieldByIndex(3);
                        StringAt(arr78, i) =
                            ECBase::ECString(static_cast<const wchar_t *>(item.ReadStringPtr(emitter, &fallback.name)));
                    }
                }
            }
        }
    }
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

// FUNCTION: 0x007DB900
EC::Cutscene::Actor::ActionLinkToActor::ActionLinkToActor(Gff4::StructReader *gffStruct, Actor *actor)
    : Action(gffStruct, actor)
{
    int buf[4];
    Gff4::StructReader *reader = gffStruct;
    actor = 0;
    void *field = ((Gff4::TemplateView *)reader->GetTemplateView(buf))->FindFieldById(0x15fe);
    actorId = reader->ReadDword((unsigned int *)field, (unsigned int *)&actor);
    actor = 0;
    field = ((Gff4::TemplateView *)reader->GetTemplateView(buf))->FindFieldById(0x15ff);
    field4C = reader->ReadDword((unsigned int *)field, (unsigned int *)&actor);
    *(unsigned char *)&actor = 0;
    field = ((Gff4::TemplateView *)reader->GetTemplateView(buf))->FindFieldById(0x1604);
    flag49 = reader->ReadByte(field, (unsigned char *)&actor) != 0;
    *(unsigned char *)&actor = 0;
    field = ((Gff4::TemplateView *)reader->GetTemplateView(buf))->FindFieldById(0x1605);
    flag48 = reader->ReadByte(field, (unsigned char *)&actor) != 0;
}
