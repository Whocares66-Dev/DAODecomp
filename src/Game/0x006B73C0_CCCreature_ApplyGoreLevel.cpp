// Candidate for 0x006B73C0 CCCreature::ApplyGoreLevel.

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

class ScriptBackend;

class CAppearance {
public:
    float ForScript_GetCreatureGoreLevel();
};

bool SetModelGoreThreshold(void* model, float goreLevel);

class CCCreature {
public:
    int pad0[0x70 / 4];      // 0x000 - 0x06F
    SEffectsHolder effects;  // 0x070
    bool ApplyGoreLevel(ScriptBackend* backend);
};

// FUNCTION: 0x006B73C0
bool CCCreature::ApplyGoreLevel(ScriptBackend* backend)
{
    void* model = effects.GetAnimation();
    if (model != 0)
    {
        float level = ((CAppearance*)backend)->ForScript_GetCreatureGoreLevel();
        return SetModelGoreThreshold(model, level);
    }
    return true;
}
