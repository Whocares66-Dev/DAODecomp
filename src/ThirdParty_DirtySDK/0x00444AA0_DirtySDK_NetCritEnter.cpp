#include <windows.h>
namespace DirtySDK {
struct NetCrit { DWORD owner; int count; LONG flag; CRITICAL_SECTION section; };
extern NetCrit g_netCrit;
// FUNCTION: 0x00444AA0
void NetCritEnter(NetCrit* crit) {
    void (WINAPI *enter)(LPCRITICAL_SECTION) = EnterCriticalSection;
    LONG (WINAPI *exchange)(LONG volatile*, LONG) = InterlockedExchange;
    NetCrit* lock = crit ? crit : &g_netCrit;
    for (;;) {
        NetCrit* current = crit ? crit : &g_netCrit;
        if (current->owner == GetCurrentThreadId()) {
            ++current->count;
            return;
        }
        if (exchange(&current->flag, 1) == 0) {
            enter(&current->section);
            current->owner = GetCurrentThreadId();
            ++current->count;
            return;
        }
        enter(&lock->section);
        if (exchange(&lock->flag, 1) == 0) {
            DWORD id = GetCurrentThreadId();
            ++lock->count;
            lock->owner = id;
            return;
        }
        LeaveCriticalSection(&lock->section);
        Sleep(1);
    }
}
}

