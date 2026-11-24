#include "ECBase/ECString.h"
#include <stdlib.h>


class GdaTables {
public:
    static unsigned char __cdecl AnimTypeHasFlag(unsigned int animId, unsigned int mask);
    static int __cdecl GetAnimReplacement(int animId);
};

class CCCreature {
public:
    int AnimationStepLength(int animId);
};

class Animation {
public:
    int BlendLength(int lengthMs, float x);
};

class AnimBase;

class CCObject {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void* vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void Play(int animId, float speed, float blend, unsigned char flag);
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    virtual void vf57();
    virtual void vf58();
    virtual void vf59();
    virtual void vf60();
    virtual void vf61();
    virtual void vf62();
    virtual void vf63();
    virtual void vf64();
    virtual void vf65();
    virtual void vf66();
    virtual void vf67();
    virtual void vf68();
    virtual void OnAnimationPlayed();

    int pad0[0x54];
    AnimBase* animBase;          // 0x154
    int pad1[0x9E];
    int field3D0;            // 0x3D0

    bool HasAnimation(int id);
    unsigned char IsAnimationLooping(int animId);
    void PlayOnAnimBase(unsigned int anim, float speed, float blend, float zero, ECBase::ECString* name1, ECBase::ECString* name2, int rootMotion);
    void QueueLoopingAnimationRequest(unsigned int animId, int durationMs, float speed, int flag);
    void QueueOnceAnimationRequest(unsigned int animId, int durationMs, float speed, int flag);
};

// The two names are the caller's temporaries (no /GS buffer cookie); the second is built first.
static __forceinline void PlayNamed(CCObject* self, unsigned int anim, float speed, float blend,
                                    const ECBase::ECString& name1, const ECBase::ECString& name2)
{
    self->PlayOnAnimBase(anim, speed, blend, 0.0f, (ECBase::ECString*)&name1, (ECBase::ECString*)&name2, 1);
}

// FUNCTION: 0x0069B3D0
void CCObject::Play(int animId, float speed, float blend, unsigned char flag)
{
    if (blend <= -2.0f) {
        int iVar3 = ((CCCreature*)this)->AnimationStepLength(animId);
        iVar3 = ((Animation*)this)->BlendLength(iVar3, blend);
        blend = (float)(1000.0 / iVar3);
    }
    if (GdaTables::AnimTypeHasFlag(animId, 2) != 1) {
        if (HasAnimation(animId)) {
            if (animBase != 0) {
                if (animId == 1) {
                    int r = rand();
                    // animId is 1 here; retaining it in the divisor produces VC8's idiv.
                    float jitter = (float)(r % (90 * animId)) / 100.0 - 0.44999998807907104;
                    speed = jitter + speed;
                }
                PlayNamed(this, animId, speed, blend, L"", L"");
                field3D0 = 0;
            }
        } else {
            if (vf4() == 0) return;
            int anim = GdaTables::GetAnimReplacement((unsigned short)animId);
            if (!HasAnimation(anim)) return;
            PlayNamed(this, anim, speed, blend, L"", L"");
            field3D0 = 0;
        }
        OnAnimationPlayed();
    } else {
        if (IsAnimationLooping(animId) == 1)
            QueueLoopingAnimationRequest(animId, -1, speed, 0);
        else
            QueueOnceAnimationRequest(animId, 0, speed, 0);
    }
}


