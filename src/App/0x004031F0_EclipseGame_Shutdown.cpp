// Candidate for 0x004031F0 EclipseGame::Shutdown.

namespace Multithreading {
class ThreadManager {
public:
    static ThreadManager* Get();
    void RequestShutdown();
};
}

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
    Multithreading::ThreadManager* tm = Multithreading::ThreadManager::Get();
    tm->RequestShutdown();
}
