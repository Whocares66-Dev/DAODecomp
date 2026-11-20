namespace DirtySDK {
struct NetConn { int unk0; int state; int unk8; };
extern NetConn* g_netConn;
// FUNCTION: 0x00444E20
int NetConnDisconnect() {
    if (g_netConn->state == 1) g_netConn->state = 0;
    return 0;
}
}
