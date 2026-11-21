namespace DirtySDK {
struct IdleHook { int proc; int ref; };
extern IdleHook g_netConnIdleHooks[32];
// FUNCTION: 0x00448090
int NetConnIdleAdd(int proc, int ref) {
    int i = 0;
    do {
        if (g_netConnIdleHooks[i].proc == proc && g_netConnIdleHooks[i].ref == ref) return -1;
        if (!g_netConnIdleHooks[i].proc) {
            g_netConnIdleHooks[i].ref = ref;
            g_netConnIdleHooks[i].proc = proc;
            return 0;
        }
        ++i;
    } while (i < 32);
    return -2;
}
}
