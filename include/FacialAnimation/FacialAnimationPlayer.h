#pragma once
#include <vector>
#include <string>
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "Graphics/IMemoryFootprint.h"
#include "Math/VectorUA4f.h"
#include "Math/Float4.h"
#include "Quaternion.h"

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
        Quaternion fadeRotation; // +0x04
        float fadePositionX;
        float fadePositionY;
        float fadePositionZ;
        float fadeScaleX;
        float fadeScaleY;
        float fadeScaleZ;
        Quaternion rotation; // +0x2C
        float positionX;
        float positionY;
        float positionZ;
        float scaleX;
        float scaleY;
        float scaleZ;
        int level;
        PoseEntry() : fadeRotation(0.0f, 0.0f, 0.0f, 1.0f), rotation(0.0f, 0.0f, 0.0f, 1.0f)
        {
        }
        PoseEntry(const PoseEntry &other)
        {
            *this = other;
        }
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
    virtual bool PlayAnimation(const ECBase::ECString *, const ECBase::ECString *, SoundEventInstance *, int,
                               bool); // 0x0084EEF0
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
    ECBase::ECDynArray<PoseEntry> poses; // +0x14, 0x58-byte entries (0x0084E98B, 0x008509CC)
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
