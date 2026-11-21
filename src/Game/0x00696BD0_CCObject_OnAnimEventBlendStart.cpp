// Candidate for 0x00696BD0 CCObject::OnAnimEventBlendStart.

#include "AnimationEvent.h"  // verified class header (tools/adopt.py)


class AnimBase {
public:
    int GetAnimationState(unsigned int animId);
    bool SetWeightById(unsigned int animId, float weight, float blendTime, void* extra);
};

class CCObject {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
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
    virtual unsigned char OnAnimEventAnimationDone(void* eventRecord);
    virtual bool FadeOutFinishedAnimation(void* event);
    virtual unsigned char OnAnimEventBlendStart(void* eventRecord);
    int pad0[0x54];
    AnimBase* animBase;
    __forceinline void SetBlend(unsigned int animId) { animBase->SetWeightById(animId, 1e-6f, 3.0f, 0); }
};

// FUNCTION: 0x00696BD0
unsigned char CCObject::OnAnimEventBlendStart(void* eventRecord)
{
    unsigned int animId = ((AnimationEvent*)eventRecord)->GetAnimationId();
    AnimBase* b = animBase;
    do {
        if (b->GetAnimationState(animId) == 1) break;
        if (b->GetAnimationState(animId) == 2) break;
        return OnAnimEventAnimationDone(eventRecord);
    } while (false);
    animBase->SetWeightById(animId, 1e-6f, 3.0f, 0);
    return 1;
}
