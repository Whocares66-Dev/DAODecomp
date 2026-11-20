namespace DirtySDK {
struct NetConn { int unk0; int state; void* upnp; };
extern NetConn* g_netConn;
void ProtoUpnpControl(void* upnp, unsigned int a, unsigned int b, int c, int d);
// FUNCTION: 0x00444DE0
unsigned int NetConnConnect() {
    NetConn* conn = g_netConn;
    if (conn->state == 0) {
        conn->state = 1;
        if (conn->upnp != 0)
            ProtoUpnpControl(conn->upnp, 0x6d616372, 0x64736367, 0, 0);
    }
    return 0;
}
}
