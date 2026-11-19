// Candidate for 0x0079F480 EffectsManager::Get. Check: python tools/daocheck.py <this file>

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
};

// FUNCTION: 0x0079F480
void* EffectsManager::Get()
{
    AIMaster* ai = g_clientExoApp->aiMaster;
    if (ai != 0) {
        return ai->effectsManager;
    }
    return 0;
}
