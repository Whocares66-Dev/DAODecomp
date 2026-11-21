// Candidate for 0x00696C50 CCObject::OnAnimEventAnimationDone.

#include "AnimationEvent.h"  // verified class header (tools/adopt.py)


struct RootMotion {
    int pad0[0x19];
    int endTimeMs;
    unsigned char hasTargetPosition;
    unsigned char hasTargetYaw;
    unsigned char runWithoutClip;
};

class AnimBase {
public:
    int pad0[0x20];
    RootMotion rootMotion;
    int GetAnimationState(unsigned int animId);
};

class CCObject {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C();
    virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void vf3C();
    virtual void vf40(); virtual void vf44(); virtual void vf48(); virtual void vf4C();
    virtual void vf50(); virtual void vf54(); virtual void vf58(); virtual void vf5C();
    virtual void vf60(); virtual void vf64(); virtual void vf68(); virtual void vf6C();
    virtual void vf70(); virtual void vf74(); virtual void vf78(); virtual void vf7C();
    virtual void vf80(); virtual void vf84(); virtual void vf88(); virtual void vf8C();
    virtual void vf90(); virtual void vf94(); virtual void vf98(); virtual void vf9C();
    virtual void vfA0(); virtual void vfA4(); virtual void vfA8(); virtual void vfAC();
    virtual void Play(int animId, float speed, float blend, unsigned char flag);
    virtual void vfB4(); virtual void vfB8(); virtual void vfBC(); virtual void vfC0();
    virtual void vfC4(); virtual void vfC8();
    virtual unsigned char OnAnimEventAnimationDone(void* eventRecord);
    virtual bool FadeOutFinishedAnimation(void* event);
    virtual void vfD4(); virtual void vfD8(); virtual void vfDC(); virtual void vfE0();
    virtual void vfE4(); virtual void vfE8(); virtual void vfEC(); virtual void vfF0();
    virtual void vfF4(); virtual void vfF8(); virtual void vfFC(); virtual void vf100();
    virtual void vf104(); virtual void vf108(); virtual void vf10C(); virtual void vf110();
    virtual void vf114(); virtual void vf118(); virtual void vf11C(); virtual void vf120();
    virtual void vf124(); virtual void vf128(); virtual void vf12C(); virtual void vf130();
    virtual void vf134(); virtual void vf138(); virtual void vf13C();
    virtual void SetActive(unsigned char active);

    int pad0[0x54];
    AnimBase* animBase;
    int pad1[0xB2];
    unsigned char unk420;
    unsigned char deactivationPending;

    unsigned char IsAnimationLooping(int animId);
    int GetPlayingAnimation();
    int GetNextAnimation();
};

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
