#pragma once
#include <vector>
#include <string>
#include "ECBase/ECDynArray.h"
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
class IFaceAnimatableNode;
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
        IFaceAnimatableNode *node;
        float fadeRotationX;
        float fadeRotationY;
        float fadeRotationZ;
        float fadeRotationW;
        float fadePositionX;
        float fadePositionY;
        float fadePositionZ;
        float fadeScaleX;
        float fadeScaleY;
        float fadeScaleZ;
        float rotationX;
        float rotationY;
        float rotationZ;
        float rotationW;
        float positionX;
        float positionY;
        float positionZ;
        float scaleX;
        float scaleY;
        float scaleZ;
        int level;
        PoseEntry()
        {
            fadeRotationX = 0.0f;
            fadeRotationY = 0.0f;
            fadeRotationZ = 0.0f;
            fadeRotationW = 1.0f;
            rotationW = 1.0f;
            rotationX = 0.0f;
            rotationY = 0.0f;
            rotationZ = 0.0f;
        }
        PoseEntry(const PoseEntry &other)
        {
            *this = other;
        }
        PoseEntry &operator=(const PoseEntry &other)
        {
            node = other.node;
            fadeRotationX = other.fadeRotationX;
            fadeRotationY = other.fadeRotationY;
            fadeRotationZ = other.fadeRotationZ;
            fadeRotationW = other.fadeRotationW;
            fadePositionX = other.fadePositionX;
            fadePositionY = other.fadePositionY;
            fadePositionZ = other.fadePositionZ;
            fadeScaleX = other.fadeScaleX;
            fadeScaleY = other.fadeScaleY;
            fadeScaleZ = other.fadeScaleZ;
            rotationX = other.rotationX;
            rotationY = other.rotationY;
            rotationZ = other.rotationZ;
            rotationW = other.rotationW;
            positionX = other.positionX;
            positionY = other.positionY;
            positionZ = other.positionZ;
            scaleX = other.scaleX;
            scaleY = other.scaleY;
            scaleZ = other.scaleZ;
            level = other.level;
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
    class BoneArray : public ECBase::ECDynArray<PoseEntry>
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
    virtual bool SetAnimatable(IFaceAnimatable *, bool);
    virtual bool BindBone(ECBase::ECString *, IFaceAnimatableNode *, int);
    virtual bool SetPoseStore(IFaceAnimatableNode *);
    virtual bool UnbindBones();
    virtual bool PlayAnimation(ECBase::ECString *, ECBase::ECString *, SoundEventInstance *, int, bool); // 0x0084EEF0
    virtual bool StopAnimation(bool fade, bool stopSound);
    virtual bool CancelFadeOut();
    virtual bool IsPlaying();
    virtual float GetAnimDuration();
    virtual bool SeekAnimation(ECBase::ECString *animName, ECBase::ECString *groupName, double time, int level);
    virtual ECBase::ECString *GetString_BC(); // &poseRootName
    OC3Ent::Face::FxActorInstance *actorInstance;
    FacialAnimationBlueprint *blueprint;
    IFaceAnimatable *animatable;
    SoundEventInstance *soundInstance;
    PoseVector poses;
    IFaceAnimatableNode *poseStore;
    Math::VectorUA4f fadeWeights0, fadeWeights1;       // +0x28
    Math::VectorUA4f currentWeights0, currentWeights1; // +0x48
    double fadeOutStartTime;
    double currentTime;
    int fadeOutLevel;
    bool looping;
    bool fadingOut;
    char pad7E[2];
    int playLevel;
    // +0x84..+0xD8: engine strings, each built by the pool string's default
    // constructor 0x004C0D90 in the constructor 0x008509A0.
    ECBase::ECString animationGroupName;
    ECBase::ECString animationName;
    ECBase::ECString poseRootName;
    ECBase::ECString poseStoreKey;
};
} // namespace FacialAnimation
