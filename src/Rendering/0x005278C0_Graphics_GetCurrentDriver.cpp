namespace Multithreading {
    unsigned int GetCurrentThreadId();
}

class Graphics {
public:
    char pad0[0xb4];
    void* driverB4;
    int unkB8;
    void* driverBC;
    static void* GetCurrentDriver();
};

extern unsigned int g_graphicsThreadId;
extern Graphics* g_graphics;

// FUNCTION: 0x005278C0
void* __cdecl Graphics::GetCurrentDriver()
{
    unsigned int tid = Multithreading::GetCurrentThreadId();
    if (tid == g_graphicsThreadId)
        return g_graphics->driverBC;
    return g_graphics->driverB4;
}
