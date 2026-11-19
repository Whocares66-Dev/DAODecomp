// Candidate for 0x007A05B0 EffectsManager::ApplyParalyze.

class EffectHolder {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void OnEffectApplied(void* effect);
};

class EffectsManager {
public:
    void StartEffectVisual(void* holder, void* effect, int flag);
    int ApplyParalyze(void* holder, void* effect);
    void** applyHandlers;
    void** removeHandlers;
};

// FUNCTION: 0x007A05B0
int EffectsManager::ApplyParalyze(void* holder, void* effect)
{
    if (effect == 0) {
        return 1;
    }
    ((int*)effect)[0xf] = 0xff;
    ((int*)effect)[0xe] = 0x3e6;
    StartEffectVisual(holder, effect, 0);
    ((EffectHolder*)holder)->OnEffectApplied(effect);
    return 0;
}
