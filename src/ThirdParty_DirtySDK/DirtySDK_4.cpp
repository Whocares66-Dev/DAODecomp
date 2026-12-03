// TOOLCHAIN: rtm
#include <windows.h>
#include "DirtySDK/NetCrit.h"

namespace DirtySDK
{
extern NetCrit g_netCrit;

struct NetCritTryResult
{
    int value;
};

static __forceinline NetCritTryResult NetCritTryImpl(NetCrit *crit)
{
    if (!crit)
        crit = &g_netCrit;
    if (crit->threadId != GetCurrentThreadId())
    {
        if (InterlockedExchange(&crit->locked, 1))
        {
            NetCritTryResult failure = {0};
            return failure;
        }
        EnterCriticalSection(&crit->section);
        crit->threadId = GetCurrentThreadId();
    }
    NetCritTryResult result = {1};
    crit->recursion += result.value;
    return result;
}

// From src/ThirdParty_DirtySDK/0x00444A50_DirtySDK_NetCritTry.cpp
// FUNCTION: 0x00444A50
int NetCritTry(NetCrit *crit)
{
    return NetCritTryImpl(crit).value;
}

} // namespace DirtySDK
