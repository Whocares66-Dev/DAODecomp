namespace DirtySDK {
struct NetConnIdleHook { int proc; int ref; };
extern NetConnIdleHook g_netConnIdleHooks[32];

// FUNCTION: 0x004480E0
int NetConnIdleDel(int proc, int ref) {
    int i = 0;
    while (g_netConnIdleHooks[i].proc != proc || g_netConnIdleHooks[i].ref != ref) {
        ++i;
        if (i >= 32)
            return -1;
    }
    g_netConnIdleHooks[i].proc = 0;
    g_netConnIdleHooks[i].ref = 0;
    return 0;
}
}
