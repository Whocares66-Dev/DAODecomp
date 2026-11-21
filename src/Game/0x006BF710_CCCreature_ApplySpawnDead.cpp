// Candidate for 0x006BF710 CCCreature::ApplySpawnDead.

void* operator_new(unsigned int size);

__forceinline void* operator new(unsigned int, void* p) { return p; }

class CGameEffect;
class CDataArrays;
class EffectMatcher;

namespace std {
template<class T> class vector {
public:
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    int pad[4];
};
}

class EffectMatcher {
public:
    static void TypeIs();
};

class ScriptVariableTable {
public:
    char pad0[0xd4];
    int ForScript_GetLocalInt(const void* key);
};

class EffectMatcherVector {
public:
    EffectMatcherVector(void (*matcher)(), int type, bool zero);
    std::vector<void*> values;
};

class CDataArrays {
public:
    void SetFlag(int index, int value);
};

class CGameEffect {
public:
    CGameEffect(int a);
    void SetCreator(int id);
    char pad0[0x28];
    int durationType;          // 0x28
    char pad1[0x54 - 0x2c];
    CDataArrays engineParams;  // 0x54
    char pad2[0x7c - 0x58];
};

class EffectsHolder {
public:
    virtual ~EffectsHolder();                 // slot 0
    virtual void vf04();                      // slot 1
    virtual void vf08();                      // slot 2
    virtual int GetDefaultEffectFlags();      // slot 3
    void RemoveMatchingEffects(void* matcherVector, bool includeProtected);
    bool HasSimulateDeath(bool flag);
    unsigned char notify;      // 0x4
    unsigned char immediate;   // 0x5
};

class SEffectsHolder : public EffectsHolder {
public:
    virtual void vf10();                      // slot 4
    virtual void vf14();                      // slot 5
    virtual void vf18();                      // slot 6
    virtual void vf1C();                      // slot 7
    virtual unsigned int Get();               // slot 8
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void RemoveDeathEffects();        // slot 21 (+0x54)
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void SEffectsHolder_OnDeath();   // slot 30 (+0x78)
    int AddEffect(void* effect);
};

class CCCreature {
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
    virtual void vf44();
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
    virtual void vf69();
    virtual void vf70();
    virtual void vf71();
    virtual void vf72();
    virtual void SetCurrentHealth(int value, int flag);  // slot 73 (+0x124)

    char pad0[0x70 - 4];
    SEffectsHolder effects;                 // 0x70
    char pad1[0x2c5 - 0x78];
    unsigned char active;                   // 0x2C5
    char pad2[0x2e0 - 0x2c6];
    ScriptVariableTable scriptVariables;          // 0x2E0
    char pad3[0x421 - 0x3b4];
    unsigned char deactivationPending;      // 0x421

    bool ApplySpawnDead();
};

// FUNCTION: 0x006BF710
bool CCCreature::ApplySpawnDead()
{
    CGameEffect* eff = 0;
    int result = 0;
    ScriptVariableTable* vars = &scriptVariables;
    unsigned char savedActive = active;
    unsigned char savedDeact = deactivationPending;
    active = 1;
    deactivationPending = 0;
    if (vars != 0)
    {
        { int key[2] = {0, 4}; result = vars->ForScript_GetLocalInt(key); }
        switch (result)
        {
        case -1:
        {
            effects.immediate = 1;
            effects.RemoveDeathEffects();
            EffectMatcherVector filter(&EffectMatcher::TypeIs, 0x415, false);
            effects.RemoveMatchingEffects(&filter, true);
            effects.immediate = 0;
        }
        break;
        case 1:
            SetCurrentHealth(0, 1);
            break;
        case 2:
            if (!effects.HasSimulateDeath(true))
            {
                eff = new CGameEffect(0x415);
                unsigned int id = effects.Get();
                eff->SetCreator(id);
                eff->durationType = 3;
                eff->engineParams.SetFlag(4, 1);
                effects.AddEffect(eff);
                effects.SEffectsHolder_OnDeath();
            }
            break;
        }
    }
    active = savedActive;
    deactivationPending = savedDeact;
    return result != 0;
}
