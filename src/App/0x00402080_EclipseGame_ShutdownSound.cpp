// Candidate for 0x00402080 EclipseGame::ShutdownSound. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class SoundManager {
public:
    static void* Get();
    void Shutdown();
};

class EclipseGame {
public:
    bool ShutdownSound();
};

// FUNCTION: 0x00402080
bool EclipseGame::ShutdownSound()
{
    SoundManager* sm = (SoundManager*)SoundManager::Get();
    sm->Shutdown();
    return true;
}
