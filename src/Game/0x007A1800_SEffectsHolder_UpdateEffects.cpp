#include "EffectsHolder.h"  // verified class header (tools/adopt.py)
class EffectsManager;

class AIMaster {
public:
    int pad0[0x68 / 4];
    EffectsManager* effectsManager;
};

class CClientExoApp {
public:
    int pad0[0x1ac / 4];
    AIMaster* aiMaster;
};

extern CClientExoApp* g_clientExoApp;

class EffectsManager {
public:
    static void* Get();
    void Update(void* param_2);
};

// stand-in body of EffectsManager::Get (0x0079F480), noinline so the compiler knows it keeps ecx
__declspec(noinline) void* EffectsManager::Get()
{
    AIMaster* ai = g_clientExoApp->aiMaster;
    if (ai != 0) {
        return ai->effectsManager;
    }
    return 0;
}



class SEffectsHolder : public EffectsHolder {
public:
    virtual void UpdateEffects();
};

// FUNCTION: 0x007A1800
void SEffectsHolder::UpdateEffects()
{
    EffectsManager* mgr = (EffectsManager*)EffectsManager::Get();
    if (mgr) {
        mgr->Update(this);
    }
}
