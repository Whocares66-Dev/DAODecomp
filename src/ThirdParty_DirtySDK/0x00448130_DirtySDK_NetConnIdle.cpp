namespace DirtySDK {
struct IdleHook { void (__cdecl *proc)(void*, unsigned); void* ref; };
extern IdleHook g_netConnIdleHooks[32];
extern unsigned DAT_00C1DBC8;
extern unsigned char DAT_00C1DBCC;
unsigned __cdecl NetTick();
int __cdecl NetConnStatus(int, int, void*, int);
// FUNCTION: 0x00448130
void NetConnIdle() {
    if (NetConnStatus('open', 0, 0, 0)) {
        unsigned tick = NetTick();
        if (!DAT_00C1DBCC) {
            DAT_00C1DBC8 = NetTick() - 5;
            DAT_00C1DBCC = 1;
        }
        if ((int)(NetTick() - DAT_00C1DBC8) >= 5) {
            DAT_00C1DBC8 = tick;
            for (IdleHook* hook = g_netConnIdleHooks; (int)hook < (int)(g_netConnIdleHooks + 32); ++hook) {
                if (hook->proc) hook->proc(hook->ref, tick);
            }
        }
    }
}
}

