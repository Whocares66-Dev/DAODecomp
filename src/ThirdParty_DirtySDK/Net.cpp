#include <windows.h>

// From src/ThirdParty_DirtySDK/0x00444980_DirtySDK_NetLibIdleThread.cpp
namespace DirtySDK
{
extern int g_netIdleThreadRun;
extern int g_netIdleThreadBusy;
void NetIdleCall();
// FUNCTION: 0x00444980
void NetLibIdleThread()
{
    g_netIdleThreadBusy = 1;
    while (g_netIdleThreadRun) {
        NetIdleCall();
        Sleep(50);
    }
    g_netIdleThreadBusy = 0;
}
}

// From src/ThirdParty_DirtySDK/0x004449C0_DirtySDK_NetTickQpc.cpp
namespace DirtySDK
{
extern __int64 g_netTickQpcPerMs;
// FUNCTION: 0x004449C0
unsigned int NetTickQpc()
{
    LARGE_INTEGER counter;
    QueryPerformanceCounter(&counter);
    return (unsigned int)(counter.QuadPart / g_netTickQpcPerMs);
}
}

// From src/ThirdParty_DirtySDK/0x00444A00_DirtySDK_NetCritInit.cpp
namespace DirtySDK
{
struct NetCrit {
    int unk0;
    int unk4;
    int unk8;
    CRITICAL_SECTION crit;
};
extern NetCrit g_netCrit;
// FUNCTION: 0x00444A00
void NetCritInit(NetCrit* crit, char* name)
{
    if (!crit)
        crit = &g_netCrit;
    crit->unk0 = 0;
    crit->unk4 = 0;
    crit->unk8 = 0;
    InitializeCriticalSection(&crit->crit);
}
}

// From src/ThirdParty_DirtySDK/0x0044C0C0_DirtySDK_NetIdleReset.cpp
namespace DirtySDK
{
extern int g_netIdleProcCount;

// FUNCTION: 0x0044C0C0
void NetIdleReset()
{
    g_netIdleProcCount = 0;
}
}

// From src/ThirdParty_DirtySDK/0x0044C0D0_DirtySDK_NetIdleAdd.cpp
namespace DirtySDK
{
extern int g_netIdleProcCount;
extern int g_netIdleProcs[];
// FUNCTION: 0x0044C0D0
void NetIdleAdd(int proc, int ref)
{
    if (proc) {
        g_netIdleProcs[g_netIdleProcCount * 2] = proc;
        g_netIdleProcs[g_netIdleProcCount * 2 + 1] = ref;
        g_netIdleProcCount = g_netIdleProcCount + 1;
    }
}
}

// From src/ThirdParty_DirtySDK/0x0044C160_DirtySDK_NetIdleSync.cpp
namespace DirtySDK
{
struct NetCritT;
extern NetCritT* g_netIdleCritPtr;
void NetCritEnter(NetCritT* crit);
void NetCritLeave(NetCritT* crit);

// FUNCTION: 0x0044C160
void NetIdleSync()
{
    NetCritEnter(g_netIdleCritPtr);
    NetCritLeave(g_netIdleCritPtr);
}
}

// From src/ThirdParty_DirtySDK/0x0044C230_DirtySDK_DirtyMemGroupEnter.cpp
namespace DirtySDK
{
extern int g_memGroupDepth;
extern int g_memGroupStack[16];

// FUNCTION: 0x0044C230
void DirtyMemGroupEnter(int group)
{
    if (g_memGroupDepth < 0x10) {
        g_memGroupDepth = g_memGroupDepth + 1;
        g_memGroupStack[g_memGroupDepth] = group;
    }
}
}

// From src/ThirdParty_DirtySDK/0x0044C250_DirtySDK_DirtyMemGroupLeave.cpp
namespace DirtySDK
{
extern int g_memGroupDepth;
// FUNCTION: 0x0044C250
void DirtyMemGroupLeave()
{
    if (g_memGroupDepth > 0) {
        --g_memGroupDepth;
    }
}
}

// From src/ThirdParty_DirtySDK/0x0044C270_DirtySDK_DirtyMemGroupQuery.cpp
namespace DirtySDK
{
extern int g_memGroupDepth;
extern int g_memGroupStack[];

// FUNCTION: 0x0044C270
int DirtyMemGroupQuery()
{
    return g_memGroupStack[g_memGroupDepth];
}
}
