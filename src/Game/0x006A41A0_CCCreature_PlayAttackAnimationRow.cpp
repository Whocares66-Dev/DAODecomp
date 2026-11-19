// Candidate for 0x006A41A0 CCCreature::PlayAttackAnimationRow.

class CCCombatData {
public:
    char pad0[0x64];
    int attackDuration;  // 0x64
};

class Animation {
public:
    int BlendLength(int lengthMs, float x);
};

class CCObject {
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
    virtual void Play(int animId, float speed, float blend, unsigned char flag);  // slot 44
    bool HasAnimation(int id);
    int AnimationLength(int id);
};

class CCCreature : public CCObject {
public:
    char pad0[0xC60 - 4];
    CCCombatData* combatData;  // 0xC60
    int PlayAttackAnimationRow(int row);
};

// FUNCTION: 0x006A41A0
int CCCreature::PlayAttackAnimationRow(int row)
{
    Animation* anim = (Animation*)this;
    if (!HasAnimation(row))
    {
        row = 0x6b;
    }
    float speed = 1.0f;
    int blend;
    int lengthMs = AnimationLength(row);
    blend = anim->BlendLength(lengthMs, -2.0f);
    CCCombatData* cd = combatData;
    if (cd != 0)
    {
        int dur = cd->attackDuration;
        if (dur > 0)
        {
            blend = anim->BlendLength(dur, -2.0f);
            int diff = lengthMs - blend;
            lengthMs = blend + dur;
            speed = (float)diff / (float)dur;
        }
    }
    Play(row, speed, (float)(1000.0 / (float)blend), 1);
    return lengthMs - blend;
}
