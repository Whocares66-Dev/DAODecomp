// TOOLCHAIN: rtm
#include <winsock2.h>
#include "Fesl/FeslAlloc.h"
#include "DirtySDK/ProtoUdp.h"
#include "DirtySDK/Net.h"
#include "DirtySDK/NetCrit.h"
#include "DirtySDK/Socket.h"
#include <string.h>
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
#include <windows.h>

namespace DirtySDK
{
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
} // namespace DirtySDK

namespace DirtySDK
{
// FUNCTION: 0x0044F530
ProtoUdpRef *ProtoUdpCreate(unsigned size, int count)
{
    unsigned capacity = ((size + 3) & ~3) + 0x14;
    capacity *= count;
    int group = DirtyMemGroupQuery();
    ProtoUdpRef *p = (ProtoUdpRef *)FESL::Alloc(capacity + 0x50, 'pudp', group);
    if (!p)
        return 0;
    memset(p, 0, 0x50);

    p->group = group;
    p->socket = 0;
    NetCritInit(&p->crit, "protoudp");
    p->buffer = (char *)p + 0x50;
    p->size = size;
    p->capacity = capacity;
    p->read = 0;
    p->write = (size + 0x14) % capacity;
    memset((void *)&p->sendAddr, 0, 16);
    return p;
}

// FUNCTION: 0x0044F5C0
int ProtoUdpRecv(ProtoUdpRef *udp, void *dest, unsigned length, ProtoUdpSender *sender)
{
    unsigned count = 0;
    if (!udp->socket)
        return -1;
    NetCritEnter(&udp->crit);
    unsigned pos = (udp->size + udp->read + 20) % udp->capacity;
    if (pos != udp->write)
    {
        char *entry = udp->buffer + pos;
        count = *(unsigned *)entry;
        if (length < count)
        {
            count = -1;
            goto done;
        }
        if (sender)
            *sender = *(ProtoUdpSender *)(entry + 4);
        memcpy(dest, entry + 20, count);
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
    return SocketSendto(udp->socket, data, length, 0, address, 0x10);
}

// FUNCTION: 0x0044F690
void ProtoUdpUpdate(ProtoUdpRef *udp)
{
    if (udp->socket && NetCritTry(&udp->crit))
    {
        while (udp->read != udp->write)
        {
            int *entry = (int *)(udp->write + udp->buffer);
            int fromStorage[4];
            sockaddr_in &from = *(sockaddr_in *)fromStorage;
            int len = 16;
            int result = SocketRecvfrom(udp->socket, (char *)(entry + 5), udp->size, 0, (sockaddr *)&from, &len);
            if (result <= 0)
                break;
            if (!((from.sin_addr.s_addr != udp->sendAddr.sin_addr.s_addr) & (udp->sendAddr.sin_addr.s_addr != 0)) &&
                !((from.sin_port != udp->sendAddr.sin_port) & (udp->sendAddr.sin_port != 0)))
            {
                entry[0] = result;
                *(sockaddr_in *)(entry + 1) = from;
                udp->write = (udp->write + udp->size + 20) % udp->capacity;
            }
        }
        NetCritLeave(&udp->crit);
        _ReadWriteBarrier();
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
    memset(&state->sendAddr, 0, 16);
    state->socket = SocketOpen(2, 2, 0);
    if (!state->socket)
        return -1;
    int addressStorage[4];
    sockaddr_in &addr = *(sockaddr_in *)addressStorage;
    addr.sin_family = 2;
    addr.sin_addr.s_addr = 0;
    ((int *)addr.sin_zero)[0] = 0;
    ((int *)addr.sin_zero)[1] = 0;
    addr.sin_port = 0;
    ((unsigned char *)&addr.sin_port)[0] = (unsigned char)(port >> 8);
    ((unsigned char *)&addr.sin_port)[1] = (unsigned char)port;
    return SocketBind(state->socket, (sockaddr *)&addr, 16);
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
    _ReadWriteBarrier();
    memset(&udp->sendAddr, 0, 16);
    _ReadWriteBarrier();
    NetCritKill(&udp->crit);
    FESL::Free(udp, 0x70756470, udp->group);
}
} // namespace DirtySDK
