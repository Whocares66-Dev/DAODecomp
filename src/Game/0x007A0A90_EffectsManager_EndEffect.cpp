class CGameEffect {
public:
    int pad0[0x12];
    int invalidWord48;
    void SetInvalidWord(int param_1);
};

struct EffectHolder {
    void** vtbl;
    unsigned char unk4;
    unsigned char flag5;
};

class EffectsManager {
public:
    int RemoveEffect(void* holder, void* effect);
    int EndEffect(void* holder, void* effect);
};

// FUNCTION: 0x007A0A90
int EffectsManager::EndEffect(void* holder, void* effect)
{
    CGameEffect* fx = (CGameEffect*)effect;
    if (fx != 0 && fx->invalidWord48 == 0) {
        fx->SetInvalidWord(1);
        int r = RemoveEffect(holder, effect);
        if (r == 1) {
            EffectHolder* h = (EffectHolder*)holder;
            typedef void (__thiscall *VFn)(void*);
            VFn fn = (VFn)h->vtbl[13];
            fn(h);
            if (h->flag5 != 0) {
                return 1;
            }
        }
        else {
            fx->SetInvalidWord(0);
        }
    }
    return 3;
}
