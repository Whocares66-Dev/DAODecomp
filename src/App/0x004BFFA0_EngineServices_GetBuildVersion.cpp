// Candidate for 0x004BFFA0 EngineServices::GetBuildVersion.

class Stub {
public:
    int GetDword_0x0();
};

class EngineServices;
extern EngineServices* g_services;

class EngineServices {
public:
    static int GetBuildVersion();
};

EngineServices* g_services;

// FUNCTION: 0x004BFFA0
int EngineServices::GetBuildVersion()
{
    Stub* p = (Stub*)g_services;
    if (p != 0)
        return p->GetDword_0x0();
    return 0;
}
