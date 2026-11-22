// Candidate for 0x004031F0 EclipseGame::Shutdown.

#include "Multithreading/ThreadManager.h"  // verified class header (tools/adopt.py)

class OnlineFeatures {
public:
    void LoadOrCreateProfile();
};

class EclipseGame {
public:
    static int s_exitCode;
    OnlineFeatures* GetOnlineFeatures();
    void RequestExit(int exitCode);
    void Shutdown();
};

// FUNCTION: 0x004031F0
void EclipseGame::Shutdown()
{
    OnlineFeatures* f = GetOnlineFeatures();
    f->LoadOrCreateProfile();
    RequestExit(s_exitCode);
    Multithreading::ThreadManager* tm = reinterpret_cast<Multithreading::ThreadManager*>(Multithreading::ThreadManager::Get());
    tm->RequestShutdown();
}
