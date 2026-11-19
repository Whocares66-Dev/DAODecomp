// Candidate for 0x00402CB0 EclipseGame::ShutdownUtilities.

class EngineServices {
public:
    ~EngineServices();
};

void operator delete(void* p);

extern EngineServices* g_services;

class EclipseGame {
public:
    bool ShutdownUtilities();
};

// FUNCTION: 0x00402CB0
bool EclipseGame::ShutdownUtilities()
{
    if (g_services != 0) {
        delete g_services;
        g_services = 0;
    }
    return true;
}
