// Candidate for 0x006A3710 CCCreature::DestroyTactics.

class PartyTactics {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(int flags);
};

namespace SmartData {
class Attribute {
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
    virtual void vf21(int flag);
    PartyTactics* Get();
};
}

class CCCreature {
public:
    int pad0[0xC00 / 4];
    SmartData::Attribute tactics;  // 0xC00
    void DestroyTactics();
};

// FUNCTION: 0x006A3710
void CCCreature::DestroyTactics()
{
    if (tactics.Get() != 0)
    {
        PartyTactics* t = tactics.Get();
        if (t != 0)
        {
            t->vf4(1);
        }
        tactics.vf21(0);
    }
}
