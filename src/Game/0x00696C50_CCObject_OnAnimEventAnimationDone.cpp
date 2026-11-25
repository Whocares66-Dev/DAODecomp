// Candidate for 0x00696C50 CCObject::OnAnimEventAnimationDone.

#include "AnimationEvent.h"  // verified class header (tools/adopt.py)
#include "RootMotion.h"  // verified class header (tools/adopt.py)




class AnimBase {
public:
    int pad0[0x20];
    RootMotion rootMotion;
    int GetAnimationState(unsigned int animId);
};

#include "CCObject.h"

__declspec(noinline) int CCObject::GetPlayingAnimation() { return 0; }
__declspec(noinline) int CCObject::GetNextAnimation() { return 0; }

// FUNCTION: 0x00696C50
unsigned char CCObject::OnAnimEventAnimationDone(void* eventRecord)
{
    void* rec = eventRecord;
    int animId = ((AnimationEvent*)rec)->GetAnimationId();
    if (IsAnimationLooping(animId) == 1) {
        return 1;
    }
    AnimBase* ab = animBase;
    if (ab->GetAnimationState(animId) == 1) {
        goto fade;
    }
    if (ab->GetAnimationState(animId) == 2) {
        goto fade;
    }
    if (animId == GetPlayingAnimation()) {
        if (deactivationPending != 0) {
            SetActive(0);
        } else {
            Play(GetNextAnimation(), 1.0f, 3.0f, 0);
        }
        animBase->rootMotion.endTimeMs = 0;
        RootMotion* rm = &animBase->rootMotion;
        rm->hasTargetPosition = 0;
        rm->hasTargetYaw = 0;
        rm->runWithoutClip = 0;
    }
    return 1;
fade:
    return FadeOutFinishedAnimation(rec);
}
