// Candidate for 0x0079F300 EffectsManager::ApplyCameraShake.

class EffectHolder {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void ApplyEffect(void* effect);
};

class EffectsManager {
public:
    int ApplyCameraShake(void* holder, void* effect);
};

// FUNCTION: 0x0079F300
int EffectsManager::ApplyCameraShake(void* holder, void* effect)
{
    if (effect != 0 && *(int*)((char*)effect + 0x28) == 2) {
        ((EffectHolder*)holder)->ApplyEffect(effect);
        return 0;
    }
    return 1;
}
