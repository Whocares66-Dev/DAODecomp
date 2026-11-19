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
    int RemoveMovementRate(void* holder, void* effect);
};

// FUNCTION: 0x007A0690
int EffectsManager::RemoveMovementRate(void* holder, void* effect)
{
    int excludedId = -1;
    if (effect != 0) {
        excludedId = *(int*)((char*)effect + 0x20);
    }
    float f = GetEffectFloatProduct(holder, 9, 1.0f, excludedId);
    f = GetEffectFloatProduct(holder, 0xb, f, excludedId);
    static_cast<EffectHolder*>(holder)->SetMovementRate(f);
    return 1;
}
