// Candidate for 0x006A0730 CCCreature::ReloadHeldItemModel.

class AnimBaseWield;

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
    virtual AnimBaseWield* GetAnimation();
};

class AnimBaseWield {
public:
    int pad0[4];              // 0x00 - 0x0F
    unsigned char flags;      // 0x10
    void ResetWeaponLods(unsigned char slot);
};

class CCCreature {
public:
    int pad0[0x70 / 4];      // 0x000 - 0x06F
    SEffectsHolder effects;  // 0x070
    void ReloadHeldItemModel(int slot);
};

// FUNCTION: 0x006A0730
void CCCreature::ReloadHeldItemModel(int slot)
{
    AnimBaseWield* anim = effects.GetAnimation();
    if (anim != 0 && (anim->flags & 2) != 0)
    {
        anim->ResetWeaponLods((unsigned char)slot);
    }
}
