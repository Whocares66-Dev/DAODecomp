// Candidate for 0x0069E550 CCCreature::SetLightSubsetIndex.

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
    virtual unsigned char vf14(int index);
};

class CCCreature {
public:
    int pad0[0x70 / 4];      // 0x000 - 0x06F
    SEffectsHolder effects;  // 0x070
    int pad1[(0xB68 - 0x74) / 4];
    int lightSubsetIndex;    // 0xB68

    void SetLightSubsetIndex(int index);
};

// FUNCTION: 0x0069E550
void CCCreature::SetLightSubsetIndex(int index)
{
    if (index != lightSubsetIndex)
    {
        AnimBase* anim = effects.GetAnimation();
        if (anim != 0)
        {
            if (anim->vf14(index))
            {
                lightSubsetIndex = index;
            }
        }
    }
}
