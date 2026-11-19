// Candidate for 0x004C0030 EngineServices::GetRandomGenerator. Check: python tools/daocheck.py <this file>

struct Stub {
    unsigned int GetDword_0x8();
};

class EngineServices {
public:
    static void* GetRandomGenerator();
};

extern Stub* g_services;

// FUNCTION: 0x004C0030
void* EngineServices::GetRandomGenerator()
{
    if (g_services != 0)
        return (void*)g_services->GetDword_0x8();
    return 0;
}
