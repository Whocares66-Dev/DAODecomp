// TOOLCHAIN: rtm
#include "DirtySDK/Net.h"
#include <windows.h>

namespace DirtySDK
{
extern int g_netIdleThreadRun;

extern int g_netIdleThreadBusy;

void NetIdleCall();

extern __int64 g_netTickQpcPerMs;

extern NetCrit g_netCrit;

extern int g_netIdleProcCount;

extern int g_netIdleProcs[];

struct NetCritT;

extern NetCritT *g_netIdleCritPtr;

void NetCritEnter(NetCritT *crit);

void NetCritLeave(NetCritT *crit);

extern int g_memGroupDepth;

extern int g_memGroupStack[16];

extern int g_memGroupStack[];

// FUNCTION: 0x0044C230
void DirtyMemGroupEnter(int group)
{
    if (g_memGroupDepth < 0x10)
    {
        g_memGroupDepth = g_memGroupDepth + 1;
        g_memGroupStack[g_memGroupDepth] = group;
    }
}

// FUNCTION: 0x0044C250
void DirtyMemGroupLeave()
{
    if (g_memGroupDepth > 0)
    {
        --g_memGroupDepth;
    }
}

// FUNCTION: 0x0044C270
int DirtyMemGroupQuery()
{
    return g_memGroupStack[g_memGroupDepth];
}
} // namespace DirtySDK
