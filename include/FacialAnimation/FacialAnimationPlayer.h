#pragma once
#include <vector>
#include <string>
#include "ECBase/ECString.h"
#include "Graphics/IMemoryFootprint.h"
#include "Math/VectorUA4f.h"
#include "Math/Float4.h"

namespace OC3Ent
{
namespace Face
{
class FxActorInstance;
}
} // namespace OC3Ent
class SoundEventInstance;
namespace FacialAnimation
{
class FacialAnimationBlueprint;
class IFaceAnimatable;
// The player's RTTI puts this interface between the concrete player and
// IMemoryFootprint.
class IFacialAnimationPlayer : public Graphics::IMemoryFootprint
{
};

class FacialAnimationPlayer : public IFacialAnimationPlayer
{
  public:
    class PoseEntry
    {
      public:
        int unk00;
        float unk04;
        float unk08;
        float unk0C;
        float unk10;
        float unk14;
        float unk18;
        float unk1C;
        float unk20;
        float unk24;
        float unk28;
        float unk2C;
        float unk30;
        float unk34;
        float unk38;
        float unk3C;
        float unk40;
        float unk44;
        float unk48;
        float unk4C;
        float unk50;
        int unk54;
        PoseEntry()
        {
            unk04 = 0.0f;
            unk08 = 0.0f;
            unk0C = 0.0f;
            unk10 = 1.0f;
            unk38 = 1.0f;
            unk2C = 0.0f;
            unk30 = 0.0f;
            unk34 = 0.0f;
        }
        PoseEntry(const PoseEntry &other)
        {
            *this = other;
        }
        PoseEntry &operator=(const PoseEntry &other)
        {
            unk00 = other.unk00;
            unk04 = other.unk04;
            unk08 = other.unk08;
            unk0C = other.unk0C;
            unk10 = other.unk10;
            unk14 = other.unk14;
            unk18 = other.unk18;
            unk1C = other.unk1C;
            unk20 = other.unk20;
            unk24 = other.unk24;
            unk28 = other.unk28;
            unk2C = other.unk2C;
            unk30 = other.unk30;
            unk34 = other.unk34;
            unk38 = other.unk38;
            unk3C = other.unk3C;
            unk40 = other.unk40;
            unk44 = other.unk44;
            unk48 = other.unk48;
            unk4C = other.unk4C;
            unk50 = other.unk50;
            unk54 = other.unk54;
            return *this;
        }
        ~PoseEntry()
        {
        }
    };
    // The element array at +0x14 of the player (0x58-byte PoseEntry elements,
    // std::vector layout: first at +4, last at +8; BindBone 0x0084EA30 /
    // UnbindBones 0x0084EB70 / StopAnimation 0x0084EC40 pass lea ecx,[esi+0x14]).
    // The library names its At BoneArray::At 0x0084E960 (out of range returns the
    // 0x58-byte zeroed s_default 0x00C13888) and the same object's
    // constructor/Resize/Clear PoseVector::*, so PoseVector derives from it (the
    // constructor 0x008509A0 calls PoseVector 0x008507C0 on +0x14).
    class BoneArray : public std::vector<PoseEntry>
    {
      public:
        PoseEntry *At(unsigned int index); // 0x0084E960
        static PoseEntry s_default;        // 0x00C13888
    };
    class PoseVector : public BoneArray
    {
      public:
        PoseVector(unsigned int count);
        void Resize(unsigned int count);
        void Clear(bool release);
    };
    static FacialAnimationPlayer *Create(FacialAnimationBlueprint *blueprint);
    FacialAnimationPlayer();
    void ApplyPose(double time, float weight, bool resetPose,
                   bool saveFadeStart);                          // 0x0084F550
    bool Update(double time, unsigned char ignoreVoicePosition); // 0x00850FB0
    virtual ~FacialAnimationPlayer();
    virtual void GetMemoryFootprint(int *, int *);
    virtual bool SetAnimatable(void *, bool);
    virtual bool BindBone(void *, void *, int);
    virtual bool SetPoseStore(void *);
    virtual bool UnbindBones();
    virtual bool PlayAnimation(ECBase::ECString *, ECBase::ECString *, SoundEventInstance *, int, bool); // 0x0084EEF0
    virtual bool StopAnimation(bool fade, bool stopSound);
    virtual bool CancelFadeOut();
    virtual bool IsPlaying();
    virtual float GetAnimDuration();
    virtual bool SeekAnimation(void *, void *, double, int);
    virtual int *GetString_BC();
    OC3Ent::Face::FxActorInstance *actorInstance;
    FacialAnimationBlueprint *blueprint;
    IFaceAnimatable *animatable;
    SoundEventInstance *soundInstance;
    PoseVector poses;
    void *poseStore;
    Math::Float4 v28, v38, v48, v58;
    double fadeOutStartTime;
    double currentTime;
    int unk78;
    bool looping;
    bool fadingOut;
    char pad7E[2];
    int field80;
    // +0x84..+0xD8: engine strings, each built by the pool string's default
    // constructor 0x004C0D90 in the constructor 0x008509A0.
    ECBase::ECString animationGroupName;
    ECBase::ECString animationName;
    ECBase::ECString unkBC;
    ECBase::ECString poseStoreKey;
};
} // namespace FacialAnimation
