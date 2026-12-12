// TOOLCHAIN: rtm
#include "DirtySDK/NetCrit.h"
#include "DirtySDK/Net.h"
#include <windows.h>

namespace DirtySDK
{

NetCrit g_netCrit = {0};
NetCrit g_netIdleCrit = {0};
LARGE_INTEGER g_netTickQpcPerMs = {0};
HANDLE g_netIdleThreadRun = 0;
int g_netTickUseQpc = 0;

typedef unsigned int(__cdecl *NetTickClockFn)();
NetTickClockFn g_netTickClock = 0;

// Real DirtySDK dirtylibwin.c debug hook statics (0x00C1DAAC..0x00C1DAB4)
void *g_netLibDebugParm = 0;
int(__cdecl *g_netLibDebugHook)(void *parm, const char *text) = 0;

NetCrit *g_netIdleCritPtr = &g_netIdleCrit;
volatile int g_netIdleThreadBusy = -1;

extern "C" DWORD __stdcall GetTickCount(); // the exe calls the import thunk directly (no dllimport)

// FUNCTION: 0x00444980
void NetLibIdleThread()
{
    g_netIdleThreadBusy = 1;
    while (g_netIdleThreadRun)
    {
        NetIdleCall();
        Sleep(50);
    }
    g_netIdleThreadBusy = 0;
}

// FUNCTION: 0x004449C0
unsigned int NetTickQpc()
{
    LARGE_INTEGER counter;
    QueryPerformanceCounter(&counter);
    return counter.QuadPart / g_netTickQpcPerMs.QuadPart;
}

// FUNCTION: 0x004449F0
unsigned int NetTick()
{
    return g_netTickClock();
}

// FUNCTION: 0x00444A00
inline void NetCritInit(NetCrit *crit, const char *name)
{
    if (!crit)
        crit = &g_netCrit;
    crit->threadId = 0;
    crit->recursion = 0;
    crit->locked = 0;
    InitializeCriticalSection(&crit->section);
}

// FUNCTION: 0x00444A30
inline void NetCritKill(NetCrit *crit)
{
    if (!crit)
        crit = &g_netCrit;
    crit->locked = 0;
    DeleteCriticalSection(&crit->section);
}

// FUNCTION: 0x00444A50
inline int NetCritTry(NetCrit *crit)
{
    if (!crit)
        crit = &g_netCrit;
    if (crit->threadId == GetCurrentThreadId())
    {
        ++crit->recursion;
        return 1;
    }
    if (InterlockedExchange(&crit->locked, 1))
        return 0;
    EnterCriticalSection(&crit->section);
    crit->threadId = GetCurrentThreadId();
    ++crit->recursion;
    return 1;
}

// FUNCTION: 0x00444AA0
void NetCritEnter(NetCrit *crit)
{
    NetCrit *lock = crit ? crit : &g_netCrit;
    for (;;)
    {
        if (NetCritTry(crit))
            return;
        EnterCriticalSection(&lock->section);
        if (InterlockedExchange(&lock->locked, 1) == 0)
        {
            DWORD id = GetCurrentThreadId();
            ++lock->recursion;
            lock->threadId = id;
            return;
        }
        LeaveCriticalSection(&lock->section);
        Sleep(1);
    }
}

// FUNCTION: 0x00444B30
void NetCritLeave(NetCrit *crit)
{
    if (!crit)
        crit = &g_netCrit;
    if (crit->recursion > 1)
    {
        --crit->recursion;
        return;
    }
    crit->threadId = 0;
    crit->recursion = 0;
    crit->locked = 0;
    LeaveCriticalSection(&crit->section);
}

// FUNCTION: 0x00444B70
void NetLibCreate(int priority)
{
    DWORD tid;
    NetIdleReset();
    g_netIdleThreadBusy = -1;
    NetCritInit(&g_netCrit, 0);
    NetCritInit(&g_netIdleCrit, 0);
    g_netIdleThreadRun = (HANDLE)1;
    g_netIdleThreadRun = CreateThread(0, 0, (LPTHREAD_START_ROUTINE)NetLibIdleThread, 0, 0, &tid);
    if (g_netIdleThreadRun != 0)
    {
        SetThreadPriority(g_netIdleThreadRun, priority);
        CloseHandle(g_netIdleThreadRun);
    }
    if (g_netTickUseQpc != 0 && QueryPerformanceFrequency(&g_netTickQpcPerMs))
    {
        g_netTickClock = NetTickQpc;
        g_netTickQpcPerMs.QuadPart /= 1000;
        return;
    }
    g_netTickClock = (NetTickClockFn)DirtySDK::GetTickCount;
}

// FUNCTION: 0x00444C60
void NetLibDestroy()
{
    g_netIdleThreadRun = 0;
    while (g_netIdleThreadBusy > 0)
        Sleep(1);
    NetCritKill(&g_netCrit);
    NetCritKill(&g_netIdleCrit);
}
} // namespace DirtySDK
