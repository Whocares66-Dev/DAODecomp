class EffectHolder {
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
    virtual void vfA();
    virtual void vfB();
    virtual void vfC();
    virtual void vfD();
};

class EffectsManager {
public:
    static int __stdcall EndEffect(void* holder, void* effect);
    static int __stdcall RemoveEffectAndDrop(void* holder, void* effect);
    void** applyHandlers;
    void** removeHandlers;
};

// FUNCTION: 0x007A0C20
int __stdcall EffectsManager::RemoveEffectAndDrop(void* holder, void* effect)
{
    if (effect != 0) {
        EffectsManager::EndEffect(holder, effect);
        static_cast<EffectHolder*>(holder)->vfD();
        return 1;
    }
    return 3;
}
