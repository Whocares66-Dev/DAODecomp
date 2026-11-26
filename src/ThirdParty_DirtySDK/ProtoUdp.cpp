#include <string.h>

// From src/ThirdParty_DirtySDK/0x0044F530_DirtySDK_ProtoUdpCreate.cpp
namespace FESL
{
void* Alloc(unsigned, unsigned, int);
}
namespace DirtySDK
{
struct NetCrit {
    int pad[9];
};
struct ProtoUdp {
    int unk0;
    NetCrit crit;
    int group;
    char* buffer;
    unsigned size;
    unsigned capacity;
    int unk38;
    unsigned unk3C;
    int unk40, unk44, unk48, unk4C;
};
int DirtyMemGroupQuery();
void NetCritInit(NetCrit*, char*);
// FUNCTION: 0x0044F530
ProtoUdp* ProtoUdpCreate(unsigned size, int count)
{
    unsigned capacity = ((size + 3) & ~3) + 0x14;
    capacity *= count;
    int group = DirtyMemGroupQuery();
    ProtoUdp* p = (ProtoUdp*)FESL::Alloc(capacity + 0x50, 'pudp', group);
    if (!p)
        return 0;
    memset(p, 0, 0x50);

    p->group = group;
    p->unk0 = 0;
    NetCritInit(&p->crit, "protoudp");
    p->buffer = (char*)p + 0x50;
    p->size = size;
    p->capacity = capacity;
    p->unk38 = 0;
    p->unk3C = (size + 0x14) % capacity;
    memset((void*)&p->unk40, 0, 16);
    return p;
}
}

// From src/ThirdParty_DirtySDK/0x0044F660_DirtySDK_ProtoUdpSend.cpp
namespace DirtySDK
{
int SocketSendto(int socket, int data, int length, int flags, int address, int addressLength);
// FUNCTION: 0x0044F660
int ProtoUdpSend(int* socket, int data, int length, int address, int flags)
{
    if (*socket == 0)
        return -1;
    return SocketSendto(*socket, data, length, 0, address, 0x10);
}
}

// From src/ThirdParty_DirtySDK/0x0044F780_DirtySDK_ProtoUdpOpen.cpp
namespace DirtySDK
{
struct SocketT;
struct ProtoUdpT {
    SocketT* socket;
    int pad[15];
    int unk40, unk44, unk48, unk4C;
};
struct SockAddr {
    short family;
    union {
        short port;
        struct {
            unsigned char hi, lo;
        };
    };
    int addr;
    int zero1;
    int zero2;
};
void SocketClose(SocketT*);
SocketT* SocketOpen(int, int, int);
int SocketBind(SocketT*, SockAddr*, int);
// FUNCTION: 0x0044F780
int ProtoUdpOpen(ProtoUdpT* state, int port)
{
    if (state->socket) {
        SocketClose(state->socket);
        state->socket = 0;
    }
    memset(&state->unk40, 0, 16);
    state->socket = SocketOpen(2, 2, 0);
    if (!state->socket)
        return -1;
    SockAddr addr;
    addr.family = 2;
    addr.addr = 0;
    addr.zero1 = 0;
    addr.zero2 = 0;
    addr.port = 0;
    addr.hi = (unsigned char)(port >> 8);
    addr.lo = (unsigned char)port;
    return SocketBind(state->socket, &addr, 16);
}
}
