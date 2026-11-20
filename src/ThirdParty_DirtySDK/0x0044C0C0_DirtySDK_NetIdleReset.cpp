namespace DirtySDK {
extern int g_netIdleProcCount;

// FUNCTION: 0x0044C0C0
void NetIdleReset() {
    g_netIdleProcCount = 0;
}
}
