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
    __declspec(noinline) static EffectsManager* Get();
    int AddEffect(void* holder, void** effectRef);
};

EffectsManager* EffectsManager::Get()
{
    AIMaster* ai = g_clientExoApp->aiMaster;
    if (ai != 0) {
        return ai->effectsManager;
    }
    return 0;
}

class SEffectsHolder {
public:
    int AddEffect(void* effect);
};

// FUNCTION: 0x007A1A20
int SEffectsHolder::AddEffect(void* effect)
{
    EffectsManager* mgr = EffectsManager::Get();
    if (mgr != 0) {
        return mgr->AddEffect(this, &effect);
    }
    return 0;
}
