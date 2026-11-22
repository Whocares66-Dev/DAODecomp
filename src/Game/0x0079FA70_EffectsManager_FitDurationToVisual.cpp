// Candidate for 0x0079FA70 EffectsManager::FitDurationToVisual.

class CCVisualEffect {
public:
    int GetStopMode();
};

class CCObject {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual CCVisualEffect* vf2C();
    int AnimationLength(int id);
};

class CClientExoApp {
public:
    CCObject* GetObjectById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

class EffectHolder {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44(unsigned int id, unsigned char immediate);
    unsigned char unk04;
    unsigned char immediate;
};

class CGameEffect {
public:
    int pad0[10];
    int durationType;   // +0x28
    int duration;       // +0x2c
    int pad30[17];
    unsigned int visualHandle; // +0x74
};

class EffectsManager {
public:
    void FitDurationToVisual(EffectHolder* holder, CGameEffect* effect, bool flag);
    void SelectTopEffectVisual(EffectHolder* holder, CGameEffect* effect, bool flag);
    void** applyHandlers;
    void** removeHandlers;
};

#define DAO_MAX(a, b) ((a) < (b) ? (b) : (a))
#define DAO_MIN(a, b) ((a) < (b) ? (a) : (b))

// FUNCTION: 0x0079FA70
void EffectsManager::FitDurationToVisual(EffectHolder* holder, CGameEffect* effect, bool flag)
{
    unsigned int id = effect->visualHandle;
    CCObject* obj = g_clientExoApp->GetObjectById(id);
    if (obj != 0 && obj->vf2C() != 0) {
        CCVisualEffect* vis = obj->vf2C();
        bool stop1 = vis->GetStopMode() == 1;
        int mode = effect->durationType;
        if (mode == 1) {
            if (stop1) {
                return;
            }
        } else if (mode != 2 && !stop1) {
            return;
        }
        if (!flag) {
            int dur = effect->duration;
            int total = DAO_MAX(obj->AnimationLength(0x1f6), 0);
            total += DAO_MAX(obj->AnimationLength(0x1f5), 0);
            int newDur;
            if (mode == 2) {
                int t3 = DAO_MAX(obj->AnimationLength(0x1f7), 0);
                if (stop1) {
                    newDur = DAO_MAX(DAO_MIN(dur, total) - t3, 0);
                } else {
                    newDur = DAO_MAX(dur - t3, 0);
                }
            } else {
                effect->durationType = 2;
                newDur = total;
            }
            effect->duration = newDur;
        } else if (!stop1 && mode == 1) {
            holder->vf44(id, holder->immediate);
            SelectTopEffectVisual(holder, effect, false);
        }
    }
}
