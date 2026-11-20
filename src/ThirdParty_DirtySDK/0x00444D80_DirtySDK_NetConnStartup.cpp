#include <string.h>
namespace FESL { void* __cdecl Alloc(unsigned int size, unsigned int tag, int group); }
namespace DirtySDK {
struct NetConn { int unk0; int state; void* upnp; };
extern NetConn* g_netConn;
int DirtyMemGroupQuery();
int __cdecl SocketCreate(int family);
int __cdecl ProtoUpnpCreate();
// FUNCTION: 0x00444D80
unsigned int NetConnStartup() {
    NetConn* conn = g_netConn;
    int memGroup = DirtyMemGroupQuery();
    if (conn != 0) return 0xffffffffu;
    conn = (NetConn*)FESL::Alloc(0xc, 0x6e636f6e, memGroup);
    if (conn == 0) return 0xfffffffeu;
    memset(&conn->state, 0, 8);
    int zero = 0;

    conn->unk0 = memGroup;
    conn->state = zero;
    SocketCreate(2);
    conn->upnp = (void*)ProtoUpnpCreate();
    g_netConn = (NetConn*)conn;
    return 0;
}
}


