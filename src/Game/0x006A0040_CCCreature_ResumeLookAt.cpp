// Candidate for 0x006A0040 CCCreature::ResumeLookAt.

class AnimBase;
class LookAt;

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
    int pad0[0x13C / 4];
    unsigned int animId;  // 0x13C
};

class LookAt {
public:
    int pad0[0xDC / 4];
    int state;            // 0xDC
    void Enable();
    void ResetToNeutralNoRestart();
};

class GdaTables {
public:
    static unsigned char GetAnimDisableLookAt(unsigned int animId);
};

class CCCreature {
public:
    int pad0[0x70 / 4];      // 0x000 - 0x06F
    SEffectsHolder effects;  // 0x070
    LookAt* GetLookAt();
    void ResumeLookAt();
};

// FUNCTION: 0x006A0040
void CCCreature::ResumeLookAt()
{
    AnimBase* anim = effects.GetAnimation();
    if (anim != 0)
    {
        if (GdaTables::GetAnimDisableLookAt(anim->animId))
        {
            LookAt* look = GetLookAt();
            look->ResetToNeutralNoRestart();
            return;
        }
        if (GetLookAt()->state != 1)
        {
            if (GetLookAt()->state != 2)
            {
                LookAt* look = GetLookAt();
                look->Enable();
            }
        }
    }
}
