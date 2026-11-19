class CClientExoApp {
public:
    int GetGameMode();
};
extern CClientExoApp* g_clientExoApp;

class CClientOptions {
public:
    int pad[0x1d8 / 4];
};
extern CClientOptions* g_ClientOptions;

class Stub {
public:
    bool GetByte_0xC();
};

class CDataArrays {
public:
    int GetInteger(unsigned int index);
};

class CGameEffect {
public:
    void AddElapsed(int delta);
    int pad0[0x24 / 4];
    int effectType;      // 0x24
    int durationType;    // 0x28
    int duration;        // 0x2c
    int elapsed;         // 0x30
    int pad1[(0x48 - 0x34) / 4];
    int invalid;         // 0x48
    int pad2[(0x50 - 0x4c) / 4];
    unsigned char started; // 0x50
    unsigned char pad3[3];
    CDataArrays engineParams; // 0x54
};

class EffectsManager {
public:
    int AgeEffect(void* holder, void* effect);
    bool IsVisualUnstarted(void* holder, void* effect);
    bool IsHeldOrNonVisualEffect(void* effect);
    void FitDurationToVisual(void* holder, void* effect, bool flag);
    int ApplyVisualEffect(void* holder, void* effect);
    int RemoveVisualEffect(void* holder, void* effect);
    int EndEffect(void* holder, void* effect);
};

class EffectHolder {
public:
    virtual void vf00() = 0;
    virtual void vf04() = 0;
    virtual void vf08() = 0;
    virtual void vf0C() = 0;
    virtual void vf10() = 0;
    virtual void vf14() = 0;
    virtual void vf18() = 0;
    virtual void vf1C() = 0;
    virtual void vf20() = 0;
    virtual void vf24() = 0;
    virtual void vf28() = 0;
    virtual void* vf2C() = 0;
};

// FUNCTION: 0x007A0B10
int EffectsManager::AgeEffect(void* holder, void* effect)
{
    CGameEffect* e = (CGameEffect*)effect;
    if (e == 0) {
        return 3;
    }
    if (e->invalid == 1) {
        return 1;
    }
    if (!e->started) {
        if (e->engineParams.GetInteger(2) != 0) {
            if (IsVisualUnstarted(holder, effect)) {
                goto skip;
            }
            bool held = IsHeldOrNonVisualEffect(effect);
            FitDurationToVisual(holder, effect, held);
        }
        e->started = 1;
    }
skip:
    if (e->durationType == 2 && e->started) {
        void* p = ((EffectHolder*)holder)->vf2C();
        if (p != 0 && e->started) {
            e->AddElapsed(((int*)p)[2]);
        }
        if (e->duration - e->elapsed <= 0) {
            EndEffect(holder, effect);
        }
    }
    if (e->effectType == 2) {
        int gameMode = g_clientExoApp->GetGameMode();
        bool b = ((Stub*)&g_ClientOptions->pad[0x1d8 / 4])->GetByte_0xC();
        if (!b || gameMode == 5 || gameMode == 4) {
            RemoveVisualEffect(holder, effect);
        } else {
            ApplyVisualEffect(holder, effect);
        }
    }
    if (e->invalid != 1) {
        if (e->durationType == 1 && e->started) {
            return 1;
        }
        return 3;
    }
    return 1;
}
