class EffectHolder {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void OnEffectRemoved();
};

class EffectsManager {
public:
    int RemoveEffect(void* holder, void* effect);
    int RemoveEffectKeep(void* holder, void* effect);
    void** applyHandlers;
    void** removeHandlers;
};

// FUNCTION: 0x007A0C50
int EffectsManager::RemoveEffectKeep(void* holder, void* effect)
{
    if (effect != 0) {
        if (RemoveEffect(holder, effect) == 1) {
            ((EffectHolder*)holder)->OnEffectRemoved();
        }
    }
    return 3;
}
