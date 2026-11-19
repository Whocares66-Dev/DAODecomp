class CDataArrays {
public:
    int GetInteger(unsigned int index);
    void SetInteger(unsigned int index, int value);
    void SetObject(unsigned int index, void* obj);
};

class SEffectsHolder {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void* vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual int vf3C(void* effect);
    bool HasTopDeathEffect(bool requireFlag3);
};

class EffectsManager {
public:
    int ApplyVisualEffect(void* holder, void* effect);
    void SelectTopEffectVisual(void* holder, void* effect, bool flag);
    void* applyHandlers;
    void* removeHandlers;
};

class EffectsHolder {
public:
    static unsigned char ShouldStartEffectVisual(void* effect, void* target);
};

// FUNCTION: 0x007A00A0
int EffectsManager::ApplyVisualEffect(void* holder, void* effect)
{
    if (effect != 0) {
        char* e = (char*)effect;
        if (*(int*)(e + 0x74) == -1) {
            if (*(int*)(e + 0x28) == 5 && *(int*)(e + 0x24) == 4 &&
                ((SEffectsHolder*)holder)->HasTopDeathEffect(false)) {
                return 0;
            }
            if (EffectsHolder::ShouldStartEffectVisual(effect, holder) != 0) {
                int v = ((CDataArrays*)effect)->GetInteger(0);
                ((CDataArrays*)(e + 0x54))->SetInteger(2, v);
                int id = ((SEffectsHolder*)holder)->vf3C(effect);
                *(unsigned char*)(e + 0x50) = 0;
                *(int*)(e + 0x74) = id;
                void* obj = ((SEffectsHolder*)holder)->vf20();
                ((CDataArrays*)effect)->SetObject(0, obj);
                SelectTopEffectVisual(holder, effect, true);
                return 0;
            }
            return 1;
        }
        return 3;
    }
    return 1;
}
