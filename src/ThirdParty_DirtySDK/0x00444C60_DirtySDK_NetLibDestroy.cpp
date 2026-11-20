#include <windows.h>
namespace DirtySDK {
extern int g_netIdleThreadRun;
extern volatile int g_netIdleThreadBusy;
extern int DAT_00c1da58;
extern CRITICAL_SECTION DAT_00c1da5c;
extern int DAT_00c1da7c;
extern CRITICAL_SECTION DAT_00c1da80;
// FUNCTION: 0x00444C60
void NetLibDestroy() {
    g_netIdleThreadRun = 0;
    while (g_netIdleThreadBusy > 0) Sleep(1);
    DAT_00c1da58 = 0;
    DeleteCriticalSection(&DAT_00c1da5c);
    DAT_00c1da7c = 0;
    DeleteCriticalSection(&DAT_00c1da80);
}
}
