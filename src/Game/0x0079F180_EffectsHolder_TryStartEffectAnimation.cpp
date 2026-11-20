class CGameEffect {
public:
    int GetAnimationPriority();
    bool IsSync();
};

class Stub {
public:
    CGameEffect* GetDword_0x0();
};

class EffectsHolder {
public:
    virtual ~EffectsHolder();
    virtual Stub* vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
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
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void vf60();
    virtual void vf64();
    virtual bool vf68();

    static bool TryStartEffectAnimation(EffectsHolder* holder, CGameEffect* effect);
};

// FUNCTION: 0x0079F180
bool EffectsHolder::TryStartEffectAnimation(EffectsHolder* holder, CGameEffect* effect)
{
    bool result = false;
    Stub* s = holder->vf04();
    if (s) {
        CGameEffect* top = s->GetDword_0x0();
        if (!top || top->GetAnimationPriority() <= effect->GetAnimationPriority()) {
            if (effect->IsSync())
                result = holder->vf68();
        }
    }
    return result;
}
