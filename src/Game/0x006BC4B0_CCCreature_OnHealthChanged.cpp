class Stub {
public:
    unsigned char GetByte_0xC();
};

class ScriptVariableTable {
public:
    int ForScript_GetLocalInt(const void* key);
    void ForScript_SetLocalInt(const void* key, int value, int create, bool flag);
};

class CCParty {
public:
    void UpdateSurvival();
};

class EffectsHolder {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned char HasSimulateDeath(unsigned char flag);
};

class SEffectsHolder : public EffectsHolder {
public:
    virtual void vf4(); virtual void vf5(); virtual void vf6(); virtual void vf7();
    virtual void vf8(); virtual void vf9(); virtual void vf10(); virtual void vf11();
    virtual void vf12(); virtual void vf13(); virtual void vf14(); virtual void vf15();
    virtual void vf16(); virtual void vf17(); virtual void vf18(); virtual void vf19();
    virtual void ApplyDeathEffect();
    virtual void RemoveDeathEffects();
    virtual void vf22(); virtual void vf23(); virtual void vf24(); virtual void vf25();
    virtual void vf26(); virtual void vf27(); virtual void vf28(); virtual void vf29();
    virtual void SEffectsHolder_OnDeath();
    virtual void SEffectsHolder_OnRevive();
};

class CCObject {
public:
    virtual void vf0(); virtual void vf1(); virtual void vf2(); virtual void vf3();
    virtual void vf4(); virtual void vf5(); virtual void vf6(); virtual void vf7();
    virtual void vf8(); virtual void vf9(); virtual void vf10(); virtual void vf11();
    virtual void vf12(); virtual void vf13(); virtual void vf14(); virtual void vf15();
    virtual void vf16(); virtual void vf17(); virtual void vf18(); virtual void vf19();
    virtual void vf20(); virtual void vf21(); virtual void vf22(); virtual void vf23();
    virtual void vf24(); virtual void vf25(); virtual void vf26(); virtual void vf27();
    virtual void vf28(); virtual void vf29(); virtual void vf30(); virtual void vf31();
    virtual void vf32(); virtual void vf33(); virtual void vf34(); virtual void vf35();
    virtual void vf36(); virtual void vf37(); virtual void vf38(); virtual void vf39();
    virtual int GetArea();
    virtual void vf41(); virtual void vf42(); virtual void vf43(); virtual void vf44();
    virtual void vf45(); virtual void vf46(); virtual void vf47(); virtual void vf48();
    virtual void vf49(); virtual void vf50(); virtual void vf51(); virtual void vf52();
    virtual void vf53(); virtual void vf54(); virtual void vf55(); virtual void vf56();
    virtual void vf57(); virtual void vf58(); virtual void vf59(); virtual void vf60();
    virtual void vf61(); virtual void vf62(); virtual void vf63(); virtual void vf64();
    virtual void vf65(); virtual void vf66(); virtual void vf67(); virtual void vf68();
    virtual void vf69(); virtual void vf70(); virtual void vf71();
    virtual int GetHealth();
    virtual void vf73(); virtual void vf74(); virtual void vf75(); virtual void vf76();
    virtual void vf77(); virtual void vf78(); virtual void vf79(); virtual void vf80();
    virtual void vf81(); virtual void vf82(); virtual void vf83(); virtual void vf84();
    virtual void vf85(); virtual void vf86(); virtual void vf87(); virtual void vf88();
    virtual void vf89();
    virtual int IsImmortal();
    virtual void vf91(); virtual void vf92(); virtual void vf93(); virtual void vf94();
    virtual void vf95(); virtual void vf96(); virtual void vf97(); virtual void vf98();
    virtual void vf99(); virtual void vf100(); virtual void vf101(); virtual void vf102();
    virtual void vf103(); virtual void vf104(); virtual void vf105(); virtual void vf106();
    virtual void vf107(); virtual void vf108(); virtual void vf109();
    virtual void SetGlow(int param_1);
    void RemoveInteractiveEffect();
    void ForScript_ClearAllCommands(int a, int b);
};

class CCCreature : public CCObject {
public:
    char pad0[0x70 - 4];
    SEffectsHolder effects;          // 0x070
    int pad1[(0x120 - 0x74) / 4];
    int pos[4];                      // 0x120
    int pad1b[(0x2E0 - 0x130) / 4];
    ScriptVariableTable scriptVars;  // 0x2E0
    char pad2[0x4F8 - 0x2E1];
    Stub isInParty;                  // 0x4F8
    char pad3[0xC88 - 0x4F9];
    int decayTime;                   // 0xC88

    void ForScript_ClearPerceptionList();
    CCParty* GetParty();
    int RefreshTriggerMembership(void* oldPos, void* newPos);
    void OnHealthChanged(float oldHealth, bool playEffects);
};

// FUNCTION: 0x006BC4B0
void CCCreature::OnHealthChanged(float oldHealth, bool playEffects)
{
    float zero = 0.0f;
    float health = (float)GetHealth();
    if (oldHealth > zero && health <= zero)
    {
        if (playEffects && !IsImmortal())
            effects.ApplyDeathEffect();
        ForScript_ClearPerceptionList();
        if (isInParty.GetByte_0xC())
            GetParty()->UpdateSurvival();
        SetGlow(0);
        if (!effects.HasSimulateDeath(0))
            effects.SEffectsHolder_OnDeath();
        return;
    }
    if (!(oldHealth <= zero))
        return;
    if (health > zero)
    {
        ForScript_ClearAllCommands(1, 0);
        if (playEffects)
            effects.RemoveDeathEffects();
        decayTime = 0;
        if (isInParty.GetByte_0xC())
            GetParty()->UpdateSurvival();
        if (GetArea())
            RefreshTriggerMembership(pos, pos);
        ScriptVariableTable* sv = &scriptVars;
        if (sv != 0)
        {
            int key[2] = { 0, 4 };
            if (sv->ForScript_GetLocalInt(key) == 1)
            {
                key[0] = 0;
                key[1] = 4;
                sv->ForScript_SetLocalInt(key, 0, 0, true);
            }
        }
        RemoveInteractiveEffect();
        if (!effects.HasSimulateDeath(0))
            effects.SEffectsHolder_OnRevive();
    }
}
