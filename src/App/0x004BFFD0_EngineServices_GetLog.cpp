// Candidate for 0x004BFFD0 EngineServices::GetLog.

class EngineServices;
struct Stub {
    void* GetDword_0x4();
};

extern EngineServices* g_services;

class EngineServices {
public:
    static void* GetLog();
};

EngineServices* g_services;

// FUNCTION: 0x004BFFD0
void* EngineServices::GetLog()
{
    if (g_services != 0) {
        return ((Stub*)g_services)->GetDword_0x4();
    }
    return 0;
}
