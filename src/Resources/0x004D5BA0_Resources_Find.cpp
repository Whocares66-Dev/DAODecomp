#include <windows.h>

namespace Multithreading {
DWORD GetCurrentThreadId();
}

class CClientExoApp {
public:
    int GetGameMode();
};

extern DWORD g_graphicsThreadId;
extern CClientExoApp* g_clientExoApp;

class Resources {
public:
    void* resource;
    ~Resources();
    Resources(const Resources& other);
    Resources();
    static bool WaitLoaded(Resources* self);
    static Resources FindNoWait(void* name, unsigned int mode);
    static Resources FindFast(void* name);
    static Resources Find(void* name, unsigned int mode);
};

// FUNCTION: 0x004D5BA0
Resources Resources::Find(void* name, unsigned int mode)
{
    bool graphics = Multithreading::GetCurrentThreadId() == g_graphicsThreadId;
    if (graphics && g_clientExoApp)
    {
        if (g_clientExoApp->GetGameMode() == 0 || g_clientExoApp->GetGameMode() == 1)
            return FindFast(name);
    }
    Resources local = FindNoWait(name, mode);
    if (local.resource != 0)
        WaitLoaded(&local);
    return local;
}
