class CDataArrays {
public:
    float GetFloat(unsigned int index);
};

class Effect {
public:
    char pad0[0x20];
    int id;
    char pad1[0x30];
    CDataArrays arrays;
};

class Holder {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23(float v);
};

class EffectsManager {
public:
    EffectsManager();
    void MarkStaticsInitialized();
    float GetEffectFloatProduct(void* holder, int type, float initial, int excludedId);
    int ApplyAlpha(void* holder, void* effect);
    void** applyHandlers;
    void** removeHandlers;
};

// FUNCTION: 0x007A06F0
int EffectsManager::ApplyAlpha(void* holder, void* effect)
{
    if (effect == 0) {
        return 1;
    }
    Effect* e = (Effect*)effect;
    float f = e->arrays.GetFloat(1);
    int id = e->id;
    float g = GetEffectFloatProduct(holder, 10, f, id);
    ((Holder*)holder)->Slot23(g);
    return 0;
}
