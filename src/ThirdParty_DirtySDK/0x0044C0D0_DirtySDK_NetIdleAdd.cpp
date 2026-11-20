namespace DirtySDK {
extern int g_netIdleProcCount;
extern int g_netIdleProcs[];
// FUNCTION: 0x0044C0D0
void NetIdleAdd(int proc, int ref) {
    if (proc) {
        g_netIdleProcs[g_netIdleProcCount * 2] = proc;
        g_netIdleProcs[g_netIdleProcCount * 2 + 1] = ref;
        g_netIdleProcCount = g_netIdleProcCount + 1;
    }
}
}
