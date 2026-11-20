#include <string.h>
namespace DirtySDK {
struct SocketT;
struct ProtoUdpT { SocketT* socket; int pad[15]; int unk40, unk44, unk48, unk4C; };
struct SockAddr { short family; union { short port; struct { unsigned char hi, lo; }; }; int addr; int zero1; int zero2; };
void SocketClose(SocketT*);
SocketT* SocketOpen(int, int, int);
int SocketBind(SocketT*, SockAddr*, int);
// FUNCTION: 0x0044F780
int ProtoUdpOpen(ProtoUdpT* state, int port) {
    if (state->socket) { SocketClose(state->socket); state->socket = 0; }
    memset(&state->unk40, 0, 16);
    state->socket = SocketOpen(2, 2, 0);
    if (!state->socket) return -1;
    SockAddr addr;
    addr.family = 2; addr.addr = 0; addr.zero1 = 0; addr.zero2 = 0;
    addr.port = 0; addr.hi = (unsigned char)(port >> 8); addr.lo = (unsigned char)port;
    return SocketBind(state->socket, &addr, 16);
}
}


