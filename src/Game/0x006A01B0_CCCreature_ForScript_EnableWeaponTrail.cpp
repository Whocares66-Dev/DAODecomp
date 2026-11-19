// Candidate for 0x006A01B0 CCCreature::ForScript_EnableWeaponTrail.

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
    virtual void SetWeaponTrail(int enable);  // slot 21 (+0x54)
};

class CCCreature {
public:
    int pad0[0x70 / 4];      // 0x000 - 0x06F
    SEffectsHolder effects;  // 0x070
    int pad1[(0xB6C - 0x74) / 4];
    unsigned char pad2;      // 0xB6C
    unsigned char unkB6D;    // 0xB6D
    void ForScript_EnableWeaponTrail(int enable);
};

// FUNCTION: 0x006A01B0
void CCCreature::ForScript_EnableWeaponTrail(int enable)
{
    AnimBase* anim = effects.GetAnimation();
    if (anim != 0)
    {
        unkB6D = (unsigned char)enable;
        anim->SetWeaponTrail(enable);
    }
}
