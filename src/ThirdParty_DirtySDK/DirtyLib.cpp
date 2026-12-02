// TOOLCHAIN: rtm
#include "DirtySDK/Net.h"
#include "DirtySDK/NetCrit.h"
#include <windows.h>

namespace DirtySDK
{
struct NetIdleEntry
{
    NetIdleCallback proc;
    void *ref;
};

extern int g_netIdleThreadRun;

int g_netIdleThreadBusy = -1;

__int64 g_netTickQpcPerMs;

NetCrit g_netCrit;

int g_netIdleProcCount;

NetIdleEntry g_netIdleProcs[32];

struct NetCritT;

extern NetCrit g_netIdleCrit;

NetCrit *g_netIdleCritPtr = &g_netIdleCrit;

extern int g_memGroupDepth;

extern int g_memGroupStack[16];

// FUNCTION: 0x0044C0C0
void NetIdleReset()
{
    g_netIdleProcCount = 0;
}

// FUNCTION: 0x0044C0D0
void NetIdleAdd(NetIdleCallback proc, void *ref)
{
    if (proc)
    {
        g_netIdleProcs[g_netIdleProcCount].proc = proc;
        g_netIdleProcs[g_netIdleProcCount].ref = ref;
        g_netIdleProcCount = g_netIdleProcCount + 1;
    }
}

// Clears the idle entry equal to (proc, ref); NetIdleCall closes the gap.
// FUNCTION: 0x0044C100
void NetIdleDel(NetIdleCallback proc, void *ref)
{
    if (proc != 0)
    {
        int i = 0;
        if (0 < g_netIdleProcCount)
        {
            do
            {
                if (g_netIdleProcs[i].proc == proc && g_netIdleProcs[i].ref == ref)
                {
                    g_netIdleProcs[i].proc = 0;
                    g_netIdleProcs[i].ref = 0;
                    return;
                }
                i++;
            } while (i < g_netIdleProcCount);
        }
    }
}

// FUNCTION: 0x0044C160
void NetIdleSync()
{
    NetCritEnter(g_netIdleCritPtr);
    NetCritLeave(g_netIdleCritPtr);
}

// FUNCTION: 0x0044C180
void NetIdleCall()
{
    if (NetCritTry(g_netIdleCritPtr))
    {
        for (int i = 0; i < g_netIdleProcCount; ++i)
        {
            NetIdleCallback proc = g_netIdleProcs[i].proc;
            void *ref = g_netIdleProcs[i].ref;
            if (!proc)
            {
                g_netIdleProcs[i].proc = g_netIdleProcs[g_netIdleProcCount - 1].proc;
                g_netIdleProcs[i].ref = g_netIdleProcs[g_netIdleProcCount - 1].ref;
                g_netIdleProcs[g_netIdleProcCount - 1].proc = 0;
                g_netIdleProcs[g_netIdleProcCount - 1].ref = 0;
                --g_netIdleProcCount;
                --i;
            }
            else
            {
                proc(ref);
            }
        }
        NetCritLeave(g_netIdleCritPtr);
    }
}
} // namespace DirtySDK
