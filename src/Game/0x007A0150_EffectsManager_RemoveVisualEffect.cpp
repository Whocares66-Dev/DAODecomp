// Candidate for 0x007A0150 EffectsManager::RemoveVisualEffect.

class EffectHolder {
public:
    virtual void vfn0();
    virtual void vfn1();
    virtual void vfn2();
    virtual void vfn3();
    virtual void vfn4();
    virtual void vfn5();
    virtual void vfn6();
    virtual void vfn7();
    virtual void vfn8();
    virtual void vfn9();
    virtual void vfn10();
    virtual void vfn11();
    virtual void vfn12();
    virtual void vfn13();
    virtual void vfn14();
    virtual void vfn15();
    virtual void vfn16();
    virtual void SetVisualState(int id, unsigned char mode);
    unsigned char unk4;
    unsigned char mode5;
};

struct VisualEffect {
    int pad0[0x1d];
    int visualId;   // +0x74
};

class EffectsManager {
public:
    int RemoveVisualEffect(void* holder, void* effect);
    void SelectTopEffectVisual(void* holder, void* effect, bool flag);
};

// FUNCTION: 0x007A0150
int EffectsManager::RemoveVisualEffect(void* holder, void* effect)
{
    if (effect != 0) {
        VisualEffect* e = (VisualEffect*)effect;
        if (e->visualId != -1) {
            EffectHolder* h = (EffectHolder*)holder;
            h->SetVisualState(e->visualId, h->mode5);
            e->visualId = -1;
            SelectTopEffectVisual(holder, effect, false);
        }
    }
    return 1;
}
