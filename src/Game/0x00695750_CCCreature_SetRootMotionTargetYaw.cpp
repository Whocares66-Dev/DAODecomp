// Candidate for 0x00695750 CCCreature::SetRootMotionTargetYaw.

class AnimBase;

class SEffectsHolder {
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
};

class AnimBase {
public:
    int pad0[0xE0 / 4];
    float rootMotionTargetYaw;   // 0xE0
    int unkE4;                   // 0xE4
    unsigned char unkE8;         // 0xE8
    unsigned char easeYawFlag;   // 0xE9
};

class CCCreature {
public:
    int pad0[0x70 / 4];      // 0x000 - 0x06F
    SEffectsHolder effects;  // 0x070
    void SetRootMotionTargetYaw(float yaw);
};

// FUNCTION: 0x00695750
void CCCreature::SetRootMotionTargetYaw(float yaw)
{
    AnimBase* anim = effects.GetAnimation();
    if (anim != 0)
    {
        anim->easeYawFlag = 1;
        anim->rootMotionTargetYaw = yaw;
    }
}
