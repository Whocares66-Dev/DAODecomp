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

class EffectHolder {
public:
    virtual void unk00();
    virtual void unk04();
    virtual void unk08();
    virtual void unk0C();
    virtual void unk10();
    virtual void unk14();
    virtual void unk18();
    virtual void unk1C();
    virtual void unk20();
    virtual void unk24();
    virtual void unk28();
    virtual void unk2C();
    virtual void unk30();
    virtual void unk34();
    virtual void unk38();
    virtual void unk3C();
    virtual void unk40();
    virtual void unk44();
    virtual void unk48();
    virtual void unk4C();
    virtual void unk50();
    virtual void unk54();
    virtual void SetMovementRate(float rate);
};

class EffectsManager {
public:
    float GetEffectFloatProduct(void* holder, int type, float initial, int excludedId);
    int ApplyMovementRate(void* holder, void* effect);
};

// FUNCTION: 0x007A0610
int EffectsManager::ApplyMovementRate(void* holder, void* effect)
{
    if (effect == 0) {
        return 1;
    }
    Effect* e = (Effect*)effect;
    float f = e->arrays.GetFloat(1);
    int id = e->id;
    float g = GetEffectFloatProduct(holder, 9, f, id);
    id = e->id;
    float h = GetEffectFloatProduct(holder, 0xb, g, id);
    static_cast<EffectHolder*>(holder)->SetMovementRate(h);
    return 0;
}
