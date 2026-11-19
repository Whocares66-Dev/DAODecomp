// Candidate for 0x006A3C50 CCCreature::StartRootMotionLunge.

#include <xmmintrin.h>

class AnimBase;

class EffectsHolder {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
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
    virtual AnimBase* GetAnimation();
    unsigned int GetEffectsFlags();
};

class AnimBase {
public:
    int pad0[0xD0 / 4];
    __m128 rootMotionTargetPosition;  // 0xD0
    int unkE0;                        // 0xE0
    int unkE4;                        // 0xE4
    unsigned char unkE8;              // 0xE8
    unsigned char unkE9;              // 0xE9
    unsigned char unkEA;              // 0xEA
};

class CCCreature {
public:
    int pad0[0x70 / 4];      // 0x000 - 0x06F
    EffectsHolder effects;   // 0x070
    void StartRootMotionLunge(__m128* pos);
};

// FUNCTION: 0x006A3C50
void CCCreature::StartRootMotionLunge(__m128* pos)
{
    if ((effects.GetEffectsFlags() & 1) == 0)
    {
        AnimBase* anim = effects.GetAnimation();
        if (anim != 0)
        {
            anim->unkE8 = 0;
            anim->unkE9 = 0;
            anim->unkEA = 1;
            anim->rootMotionTargetPosition = *pos;
            anim->unkE8 = 1;
            anim->unkE4 = 0x1f4;
        }
    }
}
