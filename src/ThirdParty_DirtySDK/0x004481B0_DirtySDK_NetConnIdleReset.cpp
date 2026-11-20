namespace DirtySDK {
extern int g_netConnIdleHooks[64];
// FUNCTION: 0x004481B0
void NetConnIdleReset() {
    int* p = g_netConnIdleHooks;
    do {
        if (*p != 0) {
            *p = 0;
            p[1] = 0;
        }
        p += 2;
    } while ((int)p < (int)(g_netConnIdleHooks + 64));
}
}

