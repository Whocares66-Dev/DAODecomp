struct CAnimBase {
    char pad0[0xEA];
    unsigned char flagEA;
};

class CAnimHolder {
public:
    virtual void vf0();  virtual void vf1();  virtual void vf2();  virtual void vf3();  virtual void vf4();
    virtual void vf5();  virtual void vf6();  virtual void vf7();  virtual void vf8();  virtual void vf9();
    virtual void vf10(); virtual void vf11(); virtual void vf12(); virtual void vf13(); virtual void vf14();
    virtual void vf15(); virtual void vf16(); virtual void vf17(); virtual void vf18(); virtual void vf19();
    virtual void vf20(); virtual void vf21(); virtual void vf22(); virtual void vf23();
    virtual CAnimBase* GetAnimation();
};

class CCCreature {
public:
    int pad0[0x70 / 4];
    CAnimHolder animHolder;  // 0x70 (its vfptr is at +0x70)
    unsigned char IsRootMotionLunging();
};

// FUNCTION: 0x006A3CB0
unsigned char CCCreature::IsRootMotionLunging()
{
    CAnimBase* anim = animHolder.GetAnimation();
    if (anim != 0)
    {
        return anim->flagEA;
    }
    return 0;
}
