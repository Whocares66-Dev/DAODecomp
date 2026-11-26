#include <windows.h>
#include "DirtySDK/Crypt.h"

namespace DirtySDK {
struct NetCrit { int a, b, c; CRITICAL_SECTION cs; };
extern NetCrit g_netCrit;
extern NetCrit g_netIdleCrit;
extern int g_netIdleThreadBusy;
extern HANDLE g_netIdleThreadRun;
extern int g_netTickUseQpc;
extern __int64 g_netTickQpcPerMs;
extern DWORD (__stdcall *g_netTickClock)();
void NetIdleReset();
void NetLibIdleThread();
DWORD __stdcall NetTickQpc();
DWORD __stdcall GetTickCount();

namespace DirtySDK {

// From src/ThirdParty_DirtySDK/0x00444B70_DirtySDK_NetLibCreate.cpp
// FUNCTION: 0x00444B70
void NetLibCreate(int priority) {
    DWORD tid;
    NetIdleReset();
    g_netIdleThreadBusy = -1;
    g_netCrit.a = 0;
    g_netCrit.b = 0;
    g_netCrit.c = 0;
    InitializeCriticalSection(&g_netCrit.cs);
    g_netIdleCrit.a = 0;
    g_netIdleCrit.b = 0;
    g_netIdleCrit.c = 0;
    InitializeCriticalSection(&g_netIdleCrit.cs);
    g_netIdleThreadRun = (HANDLE)1;
    g_netIdleThreadRun = CreateThread(0, 0, (LPTHREAD_START_ROUTINE)NetLibIdleThread, 0, 0, &tid);
    if (g_netIdleThreadRun != 0) {
        SetThreadPriority(g_netIdleThreadRun, priority);
        CloseHandle(g_netIdleThreadRun);
    }
    if (g_netTickUseQpc != 0 && QueryPerformanceFrequency((LARGE_INTEGER*)&g_netTickQpcPerMs)) {
        g_netTickClock = NetTickQpc;
        g_netTickQpcPerMs = g_netTickQpcPerMs / 1000;
        return;
    }
    g_netTickClock = GetTickCount;
}
}

// From src/ThirdParty_DirtySDK/0x00451030_DirtySDK_CryptBigAdd.cpp
// FUNCTION: 0x00451030
static unsigned int CryptBigAdd(unsigned short* dst, const unsigned short* src1, const unsigned short* src2, int width) {
    src1 += width;
    src2 += width;
    dst += width;
    unsigned int carry = 0;
    for (; width > 0; --width) {
        carry += *--src1;
        carry += *--src2;
        *--dst = (unsigned short)carry;
        carry >>= 16;
    }
    return carry;
}

void CryptBigModExp(void* result, void* base, int exponentSize, int modulusSize) {
    CryptBigAdd((unsigned short*)result, (const unsigned short*)base, (const unsigned short*)result, modulusSize);
}

}
