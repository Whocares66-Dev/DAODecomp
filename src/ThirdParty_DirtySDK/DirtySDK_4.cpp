// TOOLCHAIN: rtm
#include <string.h>
#include <windows.h>
#include "DirtySDK/ProtoSSL.h"
#include "DirtySDK/Crypt.h"

namespace DirtySDK
{
struct NetCritT
{
    DWORD threadId;
    LONG recursion;
    LONG locked;
    CRITICAL_SECTION section;
};
extern NetCritT g_netCrit;
struct Result
{
    int value;
};

namespace DirtySDK
{

// From src/ThirdParty_DirtySDK/0x00444A50_DirtySDK_NetCritTry.cpp
// FUNCTION: 0x00444A50
Result NetCritTry(NetCritT *crit)
{
    if (!crit)
        crit = &g_netCrit;
    if (crit->threadId != GetCurrentThreadId())
    {
        if (InterlockedExchange(&crit->locked, 1))
        {
            Result failure = {0};
            return failure;
        }
        EnterCriticalSection(&crit->section);
        crit->threadId = GetCurrentThreadId();
    }
    Result result = {1};
    crit->recursion += result.value;
    return result;
}
} // namespace DirtySDK

} // namespace DirtySDK
