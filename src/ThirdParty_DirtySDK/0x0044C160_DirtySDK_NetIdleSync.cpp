namespace DirtySDK {
struct NetCritT;
extern NetCritT* g_netIdleCritPtr;
void NetCritEnter(NetCritT* crit);
void NetCritLeave(NetCritT* crit);

// FUNCTION: 0x0044C160
void NetIdleSync() {
    NetCritEnter(g_netIdleCritPtr);
    NetCritLeave(g_netIdleCritPtr);
}
}
