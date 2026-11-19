// Candidate for 0x0079F330 EffectsManager::IsVisualUnstarted.

class VfxEntry {
public:
    int pad0[0x444 / 4];
    int field444;      // +0x444
};

class VfxManager {
public:
    static VfxManager* Get();
    VfxEntry* Find(int id);
};

class EffectHolder {
public:
    virtual void unk0();
    virtual void unk1();
    virtual void unk2();
    virtual void unk3();
    virtual void unk4();
    virtual void unk5();
    virtual void unk6();
    virtual void unk7();
    virtual void unk8();
    virtual void unk9();
    virtual void unk10();
    virtual void unk11();
    virtual void unk12();
    virtual void unk13();
    virtual void unk14();
    virtual int GetEffectVisual(void* effect);
};

class EffectInstance {
public:
    int pad0[29];
    int visualId;      // +0x74
};

class EffectsManager {
public:
    static bool __stdcall IsVisualUnstarted(void* holder, void* effect);
};

// FUNCTION: 0x0079F330
bool __stdcall EffectsManager::IsVisualUnstarted(void* holder, void* effect)
{
    EffectInstance* e = (EffectInstance*)effect;
    if (e->visualId != -1) {
        VfxEntry* v = VfxManager::Get()->Find(e->visualId);
        if (v != 0) {
            return v->field444 == 0;
        }
        e->visualId = ((EffectHolder*)holder)->GetEffectVisual(effect);
    }
    return false;
}
