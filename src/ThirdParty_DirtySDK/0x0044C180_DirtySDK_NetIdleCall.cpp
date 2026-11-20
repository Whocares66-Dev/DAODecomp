namespace DirtySDK {
struct NetCritT;
extern NetCritT* g_netIdleCritPtr;
extern int g_netIdleProcCount;
typedef void (*IdleCallback)(void*);
extern IdleCallback g_netIdleProcs[];
extern void* DAT_00c1e63c[];
extern IdleCallback DAT_00c1e630[];
extern void* DAT_00c1e634[];
int NetCritTry(NetCritT*);
void NetCritLeave(NetCritT*);
// FUNCTION: 0x0044C180
void NetIdleCall() {
    if (NetCritTry(g_netIdleCritPtr)) {
        for (int i = 0; i < g_netIdleProcCount; ++i) {
            IdleCallback proc = g_netIdleProcs[i*2];
            void* ref = ((void**)g_netIdleProcs)[i*2+1];
            if (!proc) {
                g_netIdleProcs[i*2] = g_netIdleProcs[g_netIdleProcCount*2-2];
                ((void**)g_netIdleProcs)[i*2+1] = ((void**)g_netIdleProcs)[g_netIdleProcCount*2-1];
                g_netIdleProcs[g_netIdleProcCount*2-2] = 0;
                ((void**)g_netIdleProcs)[g_netIdleProcCount*2-1] = 0;
                --g_netIdleProcCount;
                --i;
            } else {
                proc(ref);
            }
        }
        NetCritLeave(g_netIdleCritPtr);
    }
}
}
