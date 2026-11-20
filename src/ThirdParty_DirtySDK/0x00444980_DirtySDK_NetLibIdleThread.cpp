#include <windows.h>
namespace DirtySDK {
extern int g_netIdleThreadRun;
extern int g_netIdleThreadBusy;
void NetIdleCall();
// FUNCTION: 0x00444980
void NetLibIdleThread() {
    g_netIdleThreadBusy = 1;
    while (g_netIdleThreadRun) {
        NetIdleCall();
        Sleep(50);
    }
    g_netIdleThreadBusy = 0;
}
}
