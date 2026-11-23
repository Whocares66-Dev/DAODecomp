// Keep AnimationTree's compact vector separate from the string header's STL vector.
#define vector vcvector
#include "ECBase/ECString.h"
#undef vector
// Avoid the VC8 compiler/SDK disagreement on unused intrinsic declarations.
#define _interlockedbittestandset animation_bittestandset
#define _interlockedbittestandreset animation_bittestandreset
#include "Animation/AnimationTree.h"
#undef _interlockedbittestandset
#undef _interlockedbittestandreset
// Integer storage preserves the original stack frame while constructing a real ECString.
class ClipString {
 int storage[7];
public:
 ClipString(const wchar_t* s) { ((ECBase::ECString*)storage)->ECBase::ECString::ECString(s); }
 ~ClipString() { ((ECBase::ECString*)storage)->ECBase::ECString::~ECString(); }
 ECBase::ECString* get() { return (ECBase::ECString*)storage; }
};
namespace Animation { class ModelAnimationTree { public: int FindEntryIndex(const void*); }; }
namespace Multithreading { template<class T> class SynchSafePointer { public: T* target; int unk4; ~SynchSafePointer(){ Release(); } void Release(); T* Get(); }; }
class LookAt { public: void ResetToNeutral(); void ClearEyeOffsetRotation(); };
class AnimBase { public:
 virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void SetWeight(void*,float,float,void*);
 void SetRootWeightById(int,float,float);
};
class CutscenePlayer { public: char pad[0x140]; std::wstring blendtree; std::wstring blendtreeName; };
namespace Animation { class AnimationManager { public: static AnimationManager* Get(); virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual Multithreading::SynchSafePointer<AnimationTree> GetTree(std::wstring*); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual float GetAnimationLength(ECBase::ECString*); }; }
namespace EC { namespace Cutscene { class Actor { public:
 void UpdatePose(float); void RemoveAnimationsNotCovering(float); void RemoveAnimation(std::wstring*,ECBase::ECString*); void PlayOrUpdateAnimation(bool*,void*,void*,float,float); void ResetModel(); AnimBase* GetEntity(); LookAt* GetLookAt(); void* FindConversationParticipant();
 char pad0[0x150]; CutscenePlayer* player; char pad154[0xa]; bool realignWanted,realignSkipsToleranceTest; char pad160; bool realignForced; char pad162[0x450-0x162]; bool usesPose,poseHumanoid; char pad452[2]; int pose,previousPose; std::wstring treeName,poseClip; ECBase::ECString previousPoseClip,transitionClip; float poseTimeIn,transitionLength,poseSpeed,transitionDelay; bool posePlaying,transitionPlaying,previousPosePlaying,followerRuleApplied,followerEntryFound; char pad4e1[3]; float animationWeightSum;
}; } }
__forceinline float MinWeight(float a,float b) { return a < b ? a : b; }
__forceinline float MaxWeight(float a,float b) { return a > b ? a : b; }
extern const double DAT_00ADE210;
// FUNCTION: 0x007D6140
void EC::Cutscene::Actor::UpdatePose(float t) {
 float clipTime;
 if (!usesPose) return;
 if (transitionLength == 0.0f && transitionClip.size() && treeName.size()) {
  Multithreading::SynchSafePointer<Animation::AnimationTree> tree = Animation::AnimationManager::Get()->GetTree(&player->blendtree);
  if (tree.target) {
   int index = ((Animation::ModelAnimationTree*)tree.Get())->FindEntryIndex(transitionClip.c_str());
   if (index != -1) {
    ClipString clip((const wchar_t*)tree.Get()->GetNodeClipName(index));
    transitionLength = Animation::AnimationManager::Get()->GetAnimationLength(clip.get());
   }
  }
  if (transitionLength == 0.0f) transitionClip.Assign(L"");
 }
 RemoveAnimationsNotCovering(t);
 if (previousPoseClip.size() && t < transitionDelay) {
  clipTime = t + poseTimeIn; float weight = (1.0f-animationWeightSum < 0.0f) ? 0.0f : 1.0f-animationWeightSum;
  PlayOrUpdateAnimation(&previousPosePlaying,&treeName,&previousPoseClip,clipTime,weight);
 } else if (t < transitionDelay + transitionLength && transitionClip.size()) {
  float blend; clipTime = t - transitionDelay; blend=1.0f;
  if (clipTime <= 0.5f) { blend=clipTime*2.0f; float weight=((1.0f-animationWeightSum)*(1.0f-blend)<0.0f)?0.0f:(1.0f-animationWeightSum)*(1.0f-blend); PlayOrUpdateAnimation(&previousPosePlaying,&treeName,&previousPoseClip,t+poseTimeIn,weight); }
  else { RemoveAnimation(&treeName,&previousPoseClip); previousPosePlaying=false; }
  float weight=((1.0f-animationWeightSum)*blend<0.0f)?0.0f:(1.0f-animationWeightSum)*blend;
  PlayOrUpdateAnimation(&transitionPlaying,&treeName,&transitionClip,clipTime,weight); realignWanted=true;
 } else {
  RemoveAnimation(&treeName,&previousPoseClip); RemoveAnimation(&treeName,&transitionClip); previousPosePlaying=false; transitionPlaying=false;
  if (previousPoseClip.size()) poseTimeIn=0.0f;
  realignWanted=!posePlaying; realignForced=!posePlaying;
  if (!posePlaying && !transitionClip.size() && previousPose!=pose && GetLookAt()) { GetLookAt()->ResetToNeutral(); GetLookAt()->ClearEyeOffsetRotation(); realignSkipsToleranceTest=true; }
  clipTime=(t-transitionLength-transitionDelay)*poseSpeed+poseTimeIn;
  float weight=(1.0f-animationWeightSum<0.0f)?0.0f:1.0f-animationWeightSum;
  PlayOrUpdateAnimation(&posePlaying,&treeName,&poseClip,clipTime,weight);
  AnimBase* entity;
  if(followerEntryFound && (entity=GetEntity())!=0) { float w=(1<animationWeightSum?1:animationWeightSum)<DAT_00ADE210?0.0f:(1<animationWeightSum?1:animationWeightSum); entity->SetRootWeightById(1,1.0f-w,-1.0f); entity->SetWeight(&player->blendtreeName,w,-1.0f,&player->blendtreeName); }
  void* participant=FindConversationParticipant(); if(participant) *(float*)((char*)participant+0xc)=clipTime;
 }
 ResetModel();
}
