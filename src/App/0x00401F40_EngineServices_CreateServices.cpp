// Candidate for 0x00401F40 EngineServices::CreateServices.

void* operator new(unsigned int size);

class EngineServices {
public:
    EngineServices();
    static bool CreateServices();
    unsigned char pad0[0xe8];
};

extern EngineServices* g_services;

// FUNCTION: 0x00401F40
bool EngineServices::CreateServices()
{
    g_services = new EngineServices();
    return true;
}
