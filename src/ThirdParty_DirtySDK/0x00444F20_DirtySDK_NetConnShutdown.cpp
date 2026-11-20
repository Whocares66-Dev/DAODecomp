namespace FESL { void Free(void*, unsigned, unsigned); }
namespace DirtySDK {
struct NetConnRecord { unsigned group; int state; int* upnp; };
extern NetConnRecord* g_netConn;
void ProtoUpnpDestroy(int*);
void NetConnIdleReset();
void SocketDestroy(int);
// FUNCTION: 0x00444F20
int NetConnShutdown() {
    if (!g_netConn) return -1;
    int* upnp = g_netConn->upnp;
    if (upnp) {
        ProtoUpnpDestroy(upnp);
        g_netConn->upnp = 0;
    }
    NetConnIdleReset();
    if (g_netConn->state == 1) g_netConn->state = 0;
    SocketDestroy(0);
    FESL::Free(g_netConn, 0x6e636f6e, g_netConn->group);
    g_netConn = 0;
    return 0;
}
}

