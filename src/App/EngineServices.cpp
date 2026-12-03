#include "EngineServices.h"
#include <windows.h>
#include <new>
#include <string.h>
#include "ECFileAccess/Aliases.h"
#include "ECLog.h"
#include "NameSlot.h"
#include "Multithreading/Mutex.h" // verified class header (tools/adopt.py)
#include "BuildVersion.h"         // verified class header (tools/adopt.py)
#include "RandomGenerator.h"      // verified class header (tools/adopt.py)

EngineServices *g_services;

// From src/App/0x00401F40_EngineServices_CreateServices.cpp
// FUNCTION: 0x00401F40
bool EngineServices::CreateServices()
{
    g_services = new EngineServices();
    return true;
}

// FUNCTION: 0x004BFF10
void EngineServices::InitPerformanceFrequency()
{
    LARGE_INTEGER freq;
    if (QueryPerformanceFrequency(&freq) == 1)
    {
        performanceFrequency = freq.QuadPart;
    }
}

// FUNCTION: 0x004BFF40
__int64 EngineServices::GetMicroseconds()
{
    LARGE_INTEGER counter;
    if (QueryPerformanceCounter(&counter) == 1)
    {
        unsigned __int64 scaled = counter.QuadPart * 1000000;
        return scaled / performanceFrequency;
    }
    return 0;
}

// From src/App/0x004BFF90_EngineServices_GetByte_0xE4.cpp
// FUNCTION: 0x004BFF90
bool EngineServices::GetByte_0xE4()
{
    return unkE4;
}

// From src/App/0x004BFFA0_EngineServices_GetBuildVersion.cpp
// FUNCTION: 0x004BFFA0
int EngineServices::GetBuildVersion()
{
    if (g_services != 0)
    {
        return reinterpret_cast<int>(g_services->GetBuildVersionInstance());
    }
    return 0;
}

// From src/App/0x004BFFC0_EngineServices_Get.cpp
// FUNCTION: 0x004BFFC0
void *EngineServices::Get()
{
    return g_services;
}

// From src/App/0x004BFFD0_EngineServices_GetLog.cpp
// FUNCTION: 0x004BFFD0
void *EngineServices::GetLog()
{
    if (g_services != 0)
    {
        return g_services->GetLogInstance();
    }
    return 0;
}

// From src/Network/0x004C0030_EngineServices_GetRandomGenerator.cpp
// FUNCTION: 0x004C0030
void *EngineServices::GetRandomGenerator()
{
    if (g_services != 0)
        return g_services->GetRandomGeneratorInstance();
    return 0;
}

// From src/App/0x004C01A0_EngineServices_EngineServices.cpp
// FUNCTION: 0x004C01A0
EngineServices::~EngineServices()
{
    if (buildVersion != 0)
    {
        delete buildVersion;
        buildVersion = 0;
    }
    ECLog *l = log;
    if (l != 0)
    {
        delete l;
        log = 0;
    }
    ECFileAccess::Aliases *a = aliases;
    if (a != 0)
    {
        delete a;
        aliases = 0;
    }
    for (int i = 0; i < 0x31; ++i)
    {
        NameSlot *w = names[i];
        if (w != 0)
        {
            delete w;
            names[i] = 0;
        }
    }
    RandomGenerator *r = random;
    if (r != 0)
    {
        delete r;
        random = 0;
    }
    Multithreading::Mutex *m = mutex;
    if (m != 0)
    {
        delete m;
        mutex = 0;
    }
}

// FUNCTION: 0x004C0260
void EngineServices::LaunchProcess(const ECBase::ECString &app, const ECBase::ECString &cmd, bool postQuit)
{
    PROCESS_INFORMATION pi;
    STARTUPINFOW si;
    memset(&si, 0, sizeof(si));
    si.cb = sizeof(si);
    // The executable clears these bytes of si again after setting cb.
    memset(&si, 0, sizeof(pi));
    unsigned len = cmd.size();
    wchar_t *buf = new wchar_t[len + 1];
    const wchar_t *s = cmd.c_str();
    wchar_t *d = buf;
    wchar_t c;
    do
    {
        c = *s;
        *d = c;
        ++s;
        ++d;
    } while (c != 0);
    buf[cmd.size()] = 0;
    BOOL ok = CreateProcessW(app.c_str(), buf, NULL, NULL, FALSE, 0, NULL, NULL, &si, &pi);
    if (ok && postQuit)
    {
        PostQuitMessage(0);
    }
    delete[] buf;
}

__declspec(noinline) BuildVersion *EngineServices::GetBuildVersionInstance() const
{
    return buildVersion;
}

__declspec(noinline) ECLog *EngineServices::GetLogInstance() const
{
    return log;
}

__declspec(noinline) RandomGenerator *EngineServices::GetRandomGeneratorInstance() const
{
    return random;
}

__declspec(noinline) void EngineServices::InitHooks()
{
}
