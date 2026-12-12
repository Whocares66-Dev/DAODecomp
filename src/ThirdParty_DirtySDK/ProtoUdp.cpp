// TOOLCHAIN: rtm
// FLAGS: /O2 /Ob1 /Oy /GS- /Gy /GF /MT
#include <winsock2.h>
#include "Fesl/FeslAlloc.h"
#include "DirtySDK/ProtoUdp.h"
#include "DirtySDK/Net.h"
#include "DirtySDK/NetCrit.h"
#include "DirtySDK/Socket.h"
#include <string.h>
#include <windows.h>

namespace DirtySDK
{
struct ProtoUdpPacket
{
    unsigned length;
    ProtoUdpSender sender;
};

struct ProtoUdpRef
{
    SocketRec *socket;
    NetCrit crit;
    int group;
    char *buffer;
    unsigned size;
    unsigned capacity;
    unsigned read;
    unsigned write;
    sockaddr_in sendAddr;
};

// FUNCTION: 0x0044F530
ProtoUdpRef *ProtoUdpCreate(unsigned size, int count)
{
    unsigned capacity = ((size + 3) & ~3) + sizeof(ProtoUdpPacket);
    capacity *= count;
    int group = DirtyMemGroupQuery();
    ProtoUdpRef *p = (ProtoUdpRef *)FESL::Alloc(capacity + sizeof(ProtoUdpRef), 'pudp', group);
    if (!p)
        return 0;
    memset(p, 0, sizeof(*p));

    p->group = group;
    p->socket = 0;
    NetCritInit(&p->crit, "protoudp");
    p->buffer = (char *)(p + 1);
    p->size = size;
    p->capacity = capacity;
    p->read = 0;
    p->write = (size + sizeof(ProtoUdpPacket)) % capacity;
    memset(&p->sendAddr, 0, sizeof(p->sendAddr));
    return p;
}

// FUNCTION: 0x0044F5C0
int ProtoUdpRecv(ProtoUdpRef *udp, void *dest, unsigned length, ProtoUdpSender *sender)
{
    unsigned count = 0;
    if (!udp->socket)
        return -1;
    NetCritEnter(&udp->crit);
    unsigned pos = (udp->size + udp->read + sizeof(ProtoUdpPacket)) % udp->capacity;
    if (pos != udp->write)
    {
        const ProtoUdpPacket *entry = (const ProtoUdpPacket *)(udp->buffer + pos);
        count = entry->length;
        if (length < count)
        {
            count = -1;
            goto done;
        }
        if (sender)
            *sender = entry->sender;
        memcpy(dest, entry + 1, count);
        udp->read = pos;
    }
done:
    NetCritLeave(&udp->crit);
    return count;
}

// FUNCTION: 0x0044F660
int ProtoUdpSend(ProtoUdpRef *udp, const char *data, int length, const sockaddr *address)
{
    if (udp->socket == 0)
        return -1;
    return SocketSendto(udp->socket, data, length, 0, address, sizeof(*address));
}

// FUNCTION: 0x0044F690
void ProtoUdpUpdate(ProtoUdpRef *udp)
{
    int len;
    if (udp->socket && NetCritTry(&udp->crit))
    {
        while (udp->read != udp->write)
        {
            ProtoUdpPacket *entry = (ProtoUdpPacket *)(udp->write + udp->buffer);
            sockaddr_in from;
            len = sizeof(from);
            int result = SocketRecvfrom(udp->socket, (char *)(entry + 1), udp->size, 0, (sockaddr *)&from, &len);
            if (result <= 0)
                break;
            if (!((from.sin_addr.s_addr != udp->sendAddr.sin_addr.s_addr) & (udp->sendAddr.sin_addr.s_addr != 0)) &&
                !((from.sin_port != udp->sendAddr.sin_port) & (udp->sendAddr.sin_port != 0)))
            {
                entry->length = result;
                memcpy(&entry->sender, &from, sizeof(from));
                udp->write = (udp->write + udp->size + sizeof(ProtoUdpPacket)) % udp->capacity;
            }
        }
        NetCritLeave(&udp->crit);
    }
}

// FUNCTION: 0x0044F780
int ProtoUdpOpen(ProtoUdpRef *state, int port)
{
    if (state->socket)
    {
        SocketClose(state->socket);
        state->socket = 0;
    }
    memset(&state->sendAddr, 0, sizeof(state->sendAddr));
    state->socket = SocketOpen(AF_INET, SOCK_DGRAM, 0);
    if (!state->socket)
        return -1;
    sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = 0;
    ((int *)addr.sin_zero)[0] = 0;
    ((int *)addr.sin_zero)[1] = 0;
    addr.sin_port = 0;
    ((unsigned char *)&addr.sin_port)[0] = port >> 8;
    ((unsigned char *)&addr.sin_port)[1] = port;
    return SocketBind(state->socket, (sockaddr *)&addr, sizeof(addr));
}

// FUNCTION: 0x0044F810
void ProtoUdpDestroy(ProtoUdpRef *udp)
{
    SocketRec *socket = udp->socket;
    if (socket != 0)
    {
        SocketClose(socket);
        udp->socket = 0;
    }
    memset(&udp->sendAddr, 0, sizeof(udp->sendAddr));
    NetCritKill(&udp->crit);
    FESL::Free(udp, 'pudp', udp->group);
}
} // namespace DirtySDK
