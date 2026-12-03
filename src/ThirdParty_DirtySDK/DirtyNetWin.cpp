// TOOLCHAIN: rtm
// FLAGS: /O2 /Ob1 /Oy /GS- /Gy /GF /MT
#define WINSOCK_API_LINKAGE
#include <winsock2.h>
#include "Fesl/FeslAlloc.h"
#include "DirtySDK/SocketLookup.h"
#include "DirtySDK/Socket.h"
#include "DirtySDK/Net.h"
#include "DirtySDK/NetCrit.h"
#include <string.h>
#include <windows.h>

namespace DirtySDK
{
struct SocketAddrMapEntry
{
    unsigned int addr;
    unsigned int mask;
    unsigned int remap;
    unsigned int service;
    unsigned short srcPort;
    unsigned short dstPort;
};

struct SocketNameMapEntry
{
    char dnsName[0x60];
    unsigned int remap;
    unsigned int unk64;
    unsigned int unk68;
};

struct SocketRec
{
    SocketRec *next;
    SocketRec *closedNext;
    int family;
    int type;
    int protocol;
    signed char opened;
    unsigned char pad15;
    unsigned char mode;
    unsigned char pad17;
    SOCKET sock;
    char pad1C[0x20];
    unsigned short virtualPort;
    char pad3E[2];
    unsigned int callMask;
    unsigned int callLast;
    unsigned int callInterval;
    void *callRef;
    void(__cdecl *callback)(SocketRec *, int, void *);
    WSAOVERLAPPED overlapped;
    NetCrit crit;
    int lastError;
    int recvAddrLen;
    DWORD recvFlags;
    unsigned char recvPending;
    unsigned char pad99;
    sockaddr recvAddr;
    int recvLen;
    char recvBuf[0x4f0];
};

struct SocketState
{
    SocketRec *sockets;
    SocketRec *closed;
    SocketAddrMapEntry addrMap[32];
    SocketNameMapEntry nameMap[32];
    unsigned short virtualPorts[32];
    int dnsRemap;
    int memGroup;
    int version;
    unsigned address;
    int running;
    volatile int thread;
    WSAEVENT event;
    NetCrit crit;
    int(__cdecl *sendHook)(SocketRec *, int, const char *, int, const sockaddr *, void *);
    void *sendHookRef;
};

struct Name64
{
    int data[16];
};

extern NetCrit g_netCrit;
} // namespace DirtySDK

namespace DirtySDK
{
}

namespace DirtySDK
{
extern char g_socketInAddrBuf[20];
}

namespace DirtySDK
{
__forceinline void parse(SocketLookupRec *result, const char *name)
{
    for (int i = 0; i < 4; ++i)
    {
        unsigned value = 0;
        while (*name >= '0' && *name <= '9')
        {
            value = value * 10 + (*name & 15);
            ++name;
        }
        if (*name != (i < 3 ? '.' : 0) || (int)value > 255)
        {
            result->status = -2;
            result->address = 0;
            return;
        }
        result->address = (result->address << 8) | value;
        ++name;
        result->status = 1;
    }
}

SocketState *g_socketState;

// FUNCTION: 0x004481D0
static int SocketWildcardMatch(const char *pattern, const char *name)
{
    if (*pattern == '\0')
    {
        return 0;
    }
    const char *patEnd = pattern + strlen(pattern) - 1;
    if (*pattern == '*')
    {
        const char *nameEnd = name + strlen(name) - 1;
        while (nameEnd != name && patEnd != pattern && *nameEnd == *patEnd)
        {
            nameEnd--;
            patEnd--;
        }
        if (*patEnd == '*')
        {
            nameEnd++;
            patEnd++;
        }
        return strcmp(nameEnd, patEnd) == 0;
    }
    if (*patEnd == '*')
    {
        const char *p = pattern;
        const char *n = name;
        while (*n != '\0' && *p != '\0' && *n == *p)
        {
            n++;
            p++;
        }
        return *p == '*';
    }
    return strcmp(name, pattern) == 0;
}

// FUNCTION: 0x004482D0
static SocketNameMapEntry *SocketFindNameMapEntry(SocketState *state, const char *name)
{
    unsigned int i;
    SocketNameMapEntry *found;
    for (i = 0, found = 0; i < 32; ++i)
    {
        if (SocketWildcardMatch(state->nameMap[i].dnsName, name))
        {
            found = &state->nameMap[i];
            break;
        }
    }
    return found;
}

// FUNCTION: 0x00448310
static const sockaddr *SocketTranslateAddress(const sockaddr *name, sockaddr *temp)
{
    SocketState *state = g_socketState;
    const unsigned char *bytes = (const unsigned char *)name;
    unsigned int addr = (((((unsigned int)bytes[4] << 8) | bytes[5]) << 8) | bytes[6]) << 8 | bytes[7];
    unsigned int port = ((unsigned int)bytes[2] << 8) | bytes[3];
    int buf[4];
    SocketFormatDottedQuad(bytes, (char *)buf, 16);
    SocketNameMapEntry *nameEntry = SocketFindNameMapEntry(state, (const char *)buf);
    if (nameEntry != 0 && nameEntry->remap != 0)
    {
        addr = nameEntry->remap;
    }
    for (unsigned int i = 0; i < 32; ++i)
    {
        SocketAddrMapEntry *e = &state->addrMap[i];
        if (e->remap != 0 && e->addr == ((volatile unsigned int &)addr & e->mask) &&
            (e->srcPort == 0 || port == 0 || e->srcPort == port))
        {
            unsigned int dstPort = e->dstPort ? e->dstPort : port;
            *temp = *name;
            unsigned char *out = (unsigned char *)temp;
            unsigned int v = e->remap;
            out[7] = (unsigned char)v;
            v >>= 8;
            out[6] = (unsigned char)v;
            v >>= 8;
            out[5] = (unsigned char)v;
            v >>= 8;
            out[4] = (unsigned char)v;
            out[2] = (unsigned char)(dstPort >> 8);
            out[3] = (unsigned char)dstPort;
            v = e->service;
            out[11] = (unsigned char)v;
            v >>= 8;
            out[10] = (unsigned char)v;
            v >>= 8;
            out[9] = (unsigned char)v;
            v >>= 8;
            out[8] = (unsigned char)v;
            return temp;
        }
    }
    return name;
}

// FUNCTION: 0x00448410
static int SocketTranslateError(int result, int err)
{
    if (result < 0)
    {
        if (err == 0x2733 || err == 0x3e5)
        {
            result = 0;
        }
        else if (err == 0x2743 || err == 0x2751)
        {
            result = -5;
        }
        else if (err == 0x2749)
        {
            result = -2;
        }
        else if (err == 0x274d)
        {
            result = -6;
        }
        else if (err == 0x2726)
        {
            result = -11;
        }
        else if (err == 0x2746)
        {
            result = -13;
        }
        else
        {
            result = -7;
        }
    }
    return result;
}

// FUNCTION: 0x00448480
static SocketRec *SocketOpenFromHandle(SOCKET s, int family, int type, int protocol)
{
    SocketState *state = g_socketState;
    SocketRec *rec;
    u_long arg = 1;
    if (s == INVALID_SOCKET)
    {
        s = socket(family, type, protocol);
        if (s == INVALID_SOCKET)
            return 0;
    }
    rec = (SocketRec *)FESL::Alloc(sizeof(SocketRec), 0x64736f63, state->memGroup);
    memset(rec, 0, sizeof(SocketRec));
    rec->sock = s;
    ioctlsocket(s, FIONBIO, &arg);
    if (type == 2)
        setsockopt(s, SOL_SOCKET, SO_BROADCAST, (char *)&arg, 4);
    rec->family = family;
    rec->type = type;
    rec->protocol = protocol;
    memset(&rec->overlapped, 0, sizeof(rec->overlapped));
    rec->overlapped.hEvent = WSACreateEvent();
    NetCritInit(&rec->crit, "recvthread");
    NetCritEnter(0);
    rec->next = state->sockets;
    state->sockets = rec;
    NetCritLeave(0);
    return rec;
}

// FUNCTION: 0x00448570
static int SocketCloseInternal(SocketRec *sock, int shutdownFlag)
{
    SocketState *state = g_socketState;
    unsigned char found = 0;
    NetCritEnter(0);
    SocketRec **pp = &state->sockets;
    while (*pp != 0)
    {
        if (*pp == sock)
        {
            *pp = sock->next;
            found = 1;
            break;
        }
        pp = &(*pp)->next;
    }
    NetCritLeave(0);
    if (!found)
    {
        return -1;
    }
    NetIdleSync();
    NetCritEnter(0);
    WSASetEvent(state->event);
    NetCritEnter(&state->crit);
    NetCritKill(&sock->crit);
    WSACloseEvent(sock->overlapped.hEvent);
    sock->overlapped.hEvent = 0;
    NetCritLeave(&state->crit);
    NetCritLeave(0);
    if (shutdownFlag == 1 && sock->sock != INVALID_SOCKET)
    {
        shutdown(sock->sock, 2);
        closesocket(sock->sock);
    }
    sock->sock = INVALID_SOCKET;
    sock->opened = 0;
    NetCritEnter(0);
    sock->closedNext = state->closed;
    state->closed = sock;
    NetCritLeave(0);
    return 0;
}

// FUNCTION: 0x00448660
void SocketIdle(SocketState *state)
{
    unsigned now = NetTick();
    NetCritEnter(0);
    for (SocketRec *s = state->sockets; s; s = s->next)
    {
        if (s->callInterval && s->callback && s->callLast != (unsigned)-1 && now - s->callLast > s->callInterval)
        {
            s->callLast = -1;
            s->callback(s, 0, s->callRef);
            now = NetTick();
            s->callLast = now;
        }
    }
    SocketRec *s = state->closed;
    while (s)
    {
        state->closed = s->closedNext;
        FESL::Free(s, 0x64736f63, state->memGroup);
        s = state->closed;
    }
    NetCritLeave(0);
}

// FUNCTION: 0x00448710
static void SocketRecvDone(SocketRec *sock)
{
    if (sock->type != 1)
    {
        unsigned int tick = NetTick();
        ((unsigned char *)&sock->recvAddr + 8)[3] = (unsigned char)tick;
        tick >>= 8;
        ((unsigned char *)&sock->recvAddr + 8)[2] = (unsigned char)tick;
        tick >>= 8;
        ((unsigned char *)&sock->recvAddr + 8)[1] = (unsigned char)tick;
        tick >>= 8;
        ((unsigned char *)&sock->recvAddr + 8)[0] = (unsigned char)tick;
    }
    if (sock->callLast != (unsigned int)-1 && sock->callback != 0 && (sock->callMask & 2) != 0)
    {
        sock->callLast = (unsigned int)-1;
        sock->callback(sock, 0, sock->callRef);
        sock->callLast = NetTick();
    }
}

// FUNCTION: 0x00448770
static int SocketRecvPost(SocketRec *sock)
{
    WSABUF wsaBuf;
    int result = 0;
    if (sock->recvLen == 0 && sock->recvPending != 1 && sock->mode != 1)
    {
        wsaBuf.buf = sock->recvBuf;
        wsaBuf.len = sizeof(sock->recvBuf);
        sock->recvFlags = 0;
        int rc;
        if (sock->type == 2)
        {
            sock->recvAddrLen = sizeof(sock->recvAddr);
            rc = WSARecvFrom(sock->sock, &wsaBuf, 1, (LPDWORD)&sock->recvLen, &sock->recvFlags, &sock->recvAddr,
                             &sock->recvAddrLen, &sock->overlapped, 0);
        }
        else
        {
            rc = WSARecv(sock->sock, &wsaBuf, 1, (LPDWORD)&sock->recvLen, &sock->recvFlags, &sock->overlapped, 0);
        }
        if (rc != 0)
        {
            sock->recvLen = rc;
            sock->lastError = WSAGetLastError();
            if (sock->lastError == WSA_IO_PENDING)
            {
                sock->recvPending = 1;
            }
        }
        else
        {
            result = sock->recvLen;
            if (result > 0)
            {
                SocketRecvDone(sock);
            }
        }
        return result;
    }
    return 0;
}

// FUNCTION: 0x00448850
void __cdecl SocketRecvThread()
{
    SocketState *state = g_socketState;
    volatile int *life = &g_socketState->thread;
    WSAEVENT events[64];
    *life = 1;
    memset(events, 0, sizeof(events));
    while ((volatile int &)state->running != 0)
    {
        NetCritEnter(0);
        SocketRec *sock = state->sockets;
        events[0] = state->event;
        int count = 1;
        while (sock != 0 && count < 64)
        {
            if (sock->type == 2 || sock->type == 3)
            {
                NetCritEnter(&sock->crit);
                if (sock->recvLen <= 0)
                {
                    events[count++] = sock->overlapped.hEvent;
                    if (sock->recvPending == 1)
                    {
                        if (WSAGetOverlappedResult(sock->sock, &sock->overlapped, (LPDWORD)&sock->recvLen, FALSE,
                                                   &sock->recvFlags) == TRUE)
                        {
                            sock->recvPending = 0;
                            SocketRecvDone(sock);
                        }
                        else if (WSAGetLastError() != WSA_IO_INCOMPLETE)
                        {
                            sock->recvPending = 0;
                        }
                    }
                    SocketRecvPost(sock);
                }
                NetCritLeave(&sock->crit);
            }
            sock = sock->next;
        }
        NetCritEnter(&state->crit);
        NetCritLeave(0);
        int idx = WSAWaitForMultipleEvents(count, events, FALSE, INFINITE, FALSE);
        NetCritLeave(&state->crit);
        if (idx >= 0 && idx < count)
        {
            NetCritEnter(0);
            int found = 0;
            for (sock = state->sockets; sock != 0; sock = sock->next)
            {
                if (sock->overlapped.hEvent == events[idx])
                {
                    found = 1;
                    break;
                }
            }
            if (idx == 0 || found == 1)
            {
                WSAResetEvent(events[idx]);
            }
            NetCritLeave(0);
        }
    }
    *life = 0;
}

// FUNCTION: 0x00448A10
unsigned SocketCreate(int priority)
{
    SocketState *state = g_socketState;
    int group = DirtyMemGroupQuery();
    if (state)
        return -1;
    state = (SocketState *)FESL::Alloc(0x1090, 'dsoc', group);
    if (!state)
        return -2;
    memset(state, 0, 0x1090);
    state->memGroup = group;
    g_socketState = state;
    NetLibCreate(priority);
    NetIdleAdd((NetIdleCallback)SocketIdle, state);
    int dataStorage[sizeof(WSADATA) / sizeof(int)];
    WSADATA &data = *(WSADATA *)dataStorage;
    memset(&data, 0, 400);
    WSAStartup(2, &data);
    state->version = (unsigned char)(data.wVersion >> 8) | ((unsigned char)data.wVersion << 8);
    state->event = CreateEventA(0, 0, 0, 0);
    NetCritInit(&state->crit, "recv-event-crit");
    DWORD threadId;
    state->running = 1;
    HANDLE thread = CreateThread(0, 0, (LPTHREAD_START_ROUTINE)SocketRecvThread, 0, 0, &threadId);
    state->running = (int)thread;
    if (thread)
    {
        SetThreadPriority(*(volatile HANDLE *)&state->running, priority);
        CloseHandle(*(volatile HANDLE *)&state->running);
    }
    return 0;
}

// FUNCTION: 0x00448B40
SocketRec *SocketOpen(int family, int type, int protocol)
{
    SocketState *state = g_socketState;
    SocketRec *rec;
    u_long arg = 1;
    SOCKET s = socket(family, type, protocol);
    if (s == INVALID_SOCKET)
        return 0;
    rec = (SocketRec *)FESL::Alloc(sizeof(SocketRec), 0x64736f63, state->memGroup);
    memset(rec, 0, sizeof(SocketRec));
    rec->sock = s;
    ioctlsocket(s, FIONBIO, &arg);
    if (type == 2)
        setsockopt(s, SOL_SOCKET, SO_BROADCAST, (char *)&arg, 4);
    rec->family = family;
    rec->type = type;
    rec->protocol = protocol;
    memset(&rec->overlapped, 0, sizeof(rec->overlapped));
    rec->overlapped.hEvent = WSACreateEvent();
    NetCritInit(&rec->crit, "recvthread");
    NetCritEnter(0);
    rec->next = state->sockets;
    state->sockets = rec;
    NetCritLeave(0);
    return rec;
}

// FUNCTION: 0x00448C20
void SocketClose(SocketRec *sock)
{
    SocketCloseInternal(sock, 1);
}

// FUNCTION: 0x00448C40
int SocketBind(SocketRec *sock, const sockaddr *name, int nameLength)
{
    SocketState *state = g_socketState;
    sockaddr local;
    const sockaddr_in *inet = (const sockaddr_in *)name;
    const unsigned char *bytes = (const unsigned char *)&inet->sin_addr;
    unsigned int addr = (((((unsigned int)bytes[0] << 8) | bytes[1]) << 8) | bytes[2]) << 8 | bytes[3];
    unsigned int bindAddr;
    if (addr == 0 && (bindAddr = g_socketState->address) != 0)
    {
        local = *name;
        unsigned char *out = (unsigned char *)&((sockaddr_in *)&local)->sin_addr;
        out[3] = (unsigned char)bindAddr;
        bindAddr >>= 8;
        out[2] = (unsigned char)bindAddr;
        bindAddr >>= 8;
        out[1] = (unsigned char)bindAddr;
        bindAddr >>= 8;
        out[0] = (unsigned char)bindAddr;
        name = &local;
    }
    if (sock->type == SOCK_DGRAM)
    {
        const unsigned char *portBytes = (const unsigned char *)name->sa_data;
        unsigned short port = (unsigned short)(((unsigned int)portBytes[0] << 8) | portBytes[1]);
        if (port != 0)
        {
            int i;
            for (i = 0; i < 32; ++i)
            {
                if (g_socketState->virtualPorts[i] == port)
                {
                    break;
                }
            }
            if (i < 32)
            {
                if (sock->sock != INVALID_SOCKET)
                {
                    shutdown(sock->sock, SD_BOTH);
                    closesocket(sock->sock);
                    sock->sock = INVALID_SOCKET;
                }
                sock->virtualPort = port;
                sock->mode = 1;
                return 0;
            }
        }
    }
    int err = bind(sock->sock, name, nameLength);
    err = SocketTranslateError(err, WSAGetLastError());
    if (err == 0 && (sock->type == SOCK_DGRAM || sock->type == SOCK_RAW))
    {
        WSASetEvent(state->event);
    }
    return err;
}

// FUNCTION: 0x00448D80
int SocketConnect(SocketRec *sock, const sockaddr *name, int nameLength)
{
    SocketState *state = g_socketState;
    sock->opened = 0;
    int localStorage[4];
    sockaddr &local = *(sockaddr *)localStorage;
    local.sa_family = 2;
    ((sockaddr_in &)local).sin_port = 0;
    ((sockaddr_in &)local).sin_addr.s_addr = 0;
    ((int *)&local)[2] = 0;
    ((int *)&local)[3] = 0;
    int err = SocketBind(sock, &local, sizeof(local));
    if (err < 0 && err != -11)
    {
        return err;
    }
    int res = connect(sock->sock, SocketTranslateAddress(name, &local), nameLength);
    err = SocketTranslateError(res, WSAGetLastError());
    if (err == 0 && (sock->type == 2 || sock->type == 3))
    {
        WSASetEvent(state->event);
    }
    return err;
}

// FUNCTION: 0x00448E30
SocketRec *SocketAccept(SocketRec *sock, sockaddr *addr, int *len)
{
    SocketRec *result = 0;
    if (sock->sock == INVALID_SOCKET)
    {
        return 0;
    }
    if (addr != 0 && (unsigned int)*len < 16)
    {
        return 0;
    }
    if (sock->family == 2)
    {
        SOCKET s = accept(sock->sock, addr, len);
        if (s != INVALID_SOCKET)
        {
            result = SocketOpenFromHandle(s, sock->family, sock->type, sock->protocol);
        }
    }
    return result;
}

// FUNCTION: 0x00448E90
int SocketSendto(SocketRec *sock, const char *buffer, int length, int flags, const sockaddr *to, int toLength)
{
    int(__cdecl * sendHook)(SocketRec *, int, const char *, int, const sockaddr *, void *) = g_socketState->sendHook;
    int result;
    if (sendHook != 0)
    {
        if ((result = sendHook(sock, sock->type, buffer, length, to, g_socketState->sendHookRef)) > 0)
        {
            return result;
        }
    }
    if (sock->sock == INVALID_SOCKET)
    {
        return -11;
    }
    if (sock->type == 3)
    {
        unsigned int ttl = (unsigned char)buffer[8];
        setsockopt(sock->sock, 0, 4, (const char *)&ttl, sizeof(ttl));
        int hdrLen = (buffer[0] & 0x0f) * 4;
        length -= hdrLen;
        buffer += hdrLen;
        if (length < 0)
        {
            length = 0;
        }
    }
    if (to == 0)
    {
        result = send(sock->sock, buffer, length, 0);
    }
    else
    {
        int localAddrWords[4];
        sockaddr &localAddr = *(sockaddr *)localAddrWords;
        result = sendto(sock->sock, buffer, length, 0, SocketTranslateAddress(to, &localAddr), toLength);
    }
    return SocketTranslateError(result, WSAGetLastError());
}

// FUNCTION: 0x00448F60
int __cdecl SocketRecvfrom(SocketRec *sock, char *buffer, int length, int flags, sockaddr *from, int *fromLength)
{
    SocketState *state = g_socketState;
    int result;
    int err;

    if (sock->type != 2 && sock->type != 3)
    {
        SOCKET s = sock->sock;
        if (s == INVALID_SOCKET)
        {
            return -11;
        }
        if (from != 0)
        {
            result = recvfrom(s, buffer, length, 0, from, fromLength);
            if (result > 0)
            {
                unsigned int tick = NetTick();
                unsigned char *p = (unsigned char *)from;
                p[11] = (unsigned char)tick;
                tick >>= 8;
                p[10] = (unsigned char)tick;
                tick >>= 8;
                p[9] = (unsigned char)tick;
                tick >>= 8;
                p[8] = (unsigned char)tick;
            }
        }
        else
        {
            result = recv(s, buffer, length, 0);
        }
        err = WSAGetLastError();
    }
    else
    {
        NetCritEnter(&sock->crit);
        result = sock->recvLen;
        if (result != 0 && length > 0)
        {
            if (from != 0)
            {
                *from = sock->recvAddr;
                *fromLength = sizeof(sockaddr);
            }
            if (result > 0)
            {
                if (result > length)
                {
                    result = length;
                }
                memcpy(buffer, sock->recvBuf, result);
                sock->lastError = 0;
            }
            sock->recvLen = 0;
        }
        if (sock->lastError != 0x3e5)
        {
            sock->lastError = 0;
            WSASetEvent(state->event);
        }
        err = sock->lastError;
        NetCritLeave(&sock->crit);
    }

    if (result == 0)
    {
        return -1;
    }
    return SocketTranslateError(result, err);
}

static __forceinline int SocketInfoGlobal(SocketState *state, timeval *tv, int selector, int value, void *buffer,
                                          int &count)
{
    if (selector == 'bind')
    {
        int result = -1;
        NetCritEnter(0);
        for (SocketRec *sock = state->sockets; sock != 0; sock = sock->next)
        {
            SocketInfo(sock, 'bind', 0, tv, 16);
            if (((((unsigned char *)tv)[2] << 8) | ((unsigned char *)tv)[3]) == value)
            {
                *(SocketRec **)buffer = sock;
                result = 0;
            }
        }
        NetCritLeave(0);
        return result;
    }
    if (selector == 'maxp')
        return 0x4f0;
    if (selector == 'xmap')
    {
        if (buffer != 0 && count > 0)
        {
            if ((unsigned)count > 0x280)
                count = 0x280;
            memcpy(buffer, state->addrMap, count);
            return 0;
        }
    }
    else if (selector == 'xnam')
    {
        if (buffer != 0 && count > 0)
        {
            if ((unsigned)count > 0xd80)
                count = 0xd80;
            memcpy(buffer, state->nameMap, count);
            return 0;
        }
    }
    return -1;
}

static __forceinline int SocketInfoRec(int selector, SocketRec *sock, void *buffer, int &length)
{
    timeval tv[2];
    struct
    {
        int a, b, c, d;
    } peer;
    fd_set ex;
    fd_set wr;
    if (selector == 'bind')
    {
        if (sock->mode == 1)
        {
            sockaddr_in *a = (sockaddr_in *)buffer;
            a->sin_port = 0;
            a->sin_family = 2;
            a->sin_addr.s_addr = 0;
            ((int *)buffer)[2] = 0;
            ((int *)buffer)[3] = 0;
            ((unsigned char *)buffer)[2] = (unsigned char)(sock->virtualPort >> 8);
            ((unsigned char *)buffer)[3] = (unsigned char)sock->virtualPort;
            return 0;
        }
        getsockname(sock->sock, (sockaddr *)buffer, &length);
        return 0;
    }
    if (selector == 'prot')
        return sock->protocol;
    SOCKET s = sock->sock;
    if (s == (SOCKET)-1)
        return -7;
    if (selector == 'conn' || selector == 'peer')
    {
        getpeername(s, (sockaddr *)buffer, &length);
        return 0;
    }
    if (selector == 'stat')
    {
        if (sock->opened == 0)
        {
            wr.fd_count = 1;
            ex.fd_count = 1;
            tv[0].tv_usec = 0;
            tv[0].tv_sec = 0;
            wr.fd_array[0] = s;
            ex.fd_array[0] = s;
            int n = select(1, 0, &wr, &ex, tv);
            if (n != 0)
            {
                if (ex.fd_count > 0)
                    sock->opened = -1;
                else if (wr.fd_count > 0)
                    sock->opened = 1;
            }
        }
        if (sock->opened > 0)
        {
            length = 16;
            int r = getpeername(sock->sock, (sockaddr *)&peer, &length);
            int e = WSAGetLastError();
            if (SocketTranslateError(r, e) == -2)
                sock->opened = -1;
        }
        return sock->opened;
    }
    return -1;
}

// FUNCTION: 0x004490E0
int __cdecl SocketInfo(SocketRec *sock, int selector, int value, void *buffer, int length)
{
    SocketState *state = g_socketState;
    int count = length;
    if (buffer)
        memset(buffer, 0, count);
    timeval tv[2];
    struct
    {
        int a, b, c, d;
    } peer;
    fd_set ex;
    fd_set wr;
    if (!sock)
        return SocketInfoGlobal(state, tv, selector, value, buffer, count);

    if (selector == 'bind')
    {
        if (sock->mode == 1)
        {
            sockaddr_in *a = (sockaddr_in *)buffer;
            a->sin_port = 0;
            a->sin_family = 2;
            a->sin_addr.s_addr = 0;
            ((int *)buffer)[2] = 0;
            ((int *)buffer)[3] = 0;
            ((unsigned char *)buffer)[2] = (unsigned char)(sock->virtualPort >> 8);
            ((unsigned char *)buffer)[3] = (unsigned char)sock->virtualPort;
            return 0;
        }
        getsockname(sock->sock, (sockaddr *)buffer, &length);
        return 0;
    }
    if (selector == 'prot')
        return sock->protocol;
    SOCKET s = sock->sock;
    if (s == (SOCKET)-1)
        return -7;
    if (selector == 'conn' || selector == 'peer')
    {
        getpeername(s, (sockaddr *)buffer, &length);
        return 0;
    }
    if (selector == 'stat')
    {
        if (sock->opened == 0)
        {
            wr.fd_count = 1;
            ex.fd_count = 1;
            tv[0].tv_usec = 0;
            tv[0].tv_sec = 0;
            wr.fd_array[0] = s;
            ex.fd_array[0] = s;
            int n = select(1, 0, &wr, &ex, tv);
            if (n != 0)
            {
                if (ex.fd_count > 0)
                    sock->opened = -1;
                else if (wr.fd_count > 0)
                    sock->opened = 1;
            }
        }
        if (sock->opened > 0)
        {
            length = 16;
            int r = getpeername(sock->sock, (sockaddr *)&peer, &length);
            int e = WSAGetLastError();
            if (SocketTranslateError(r, e) == -2)
                sock->opened = -1;
        }
        return sock->opened;
    }
    return -1;
}

// FUNCTION: 0x004493B0
int __cdecl SocketControl(SocketRec *pSocket, int iOption, int iData1, void *pData2, void *pData3)
{
    SocketState *pState = g_socketState;
    unsigned int iMapEntry;
    union {
        sockaddr address;
        timeval timeout;
    } work;

    if (iOption == 'ladr')
    {
        g_socketState->address = iData1;
        return 0;
    }
    else if (iOption == 'madr')
    {
        const sockaddr *pAddr = SocketTranslateAddress((const sockaddr *)pData2, &work.address);
        memcpy(pData3, pAddr, sizeof(*pAddr));
        return 0;
    }
    else if (iOption == 'ndly')
    {
        if (pSocket != 0 && pSocket->type == SOCK_STREAM)
        {
            int res = setsockopt(pSocket->sock, IPPROTO_TCP, TCP_NODELAY, (const char *)&iData1, sizeof(iData1));
            return SocketTranslateError(res, WSAGetLastError());
        }
    }
    else if (iOption == 'poll')
    {
        fd_set fdRead;
        fd_set fdExcept;
        int iCount;

        work.timeout.tv_sec = iData1 / 1000;
        FD_ZERO(&fdRead);
        FD_ZERO(&fdExcept);
        work.timeout.tv_usec = iData1 % 1000;

        if (pData2 != 0)
        {
            SocketRec **ppList = (SocketRec **)pData2;
            for (iCount = 0; (*ppList) != 0 && iCount < FD_SETSIZE; ++ppList, ++iCount)
            {
                FD_SET((*ppList)->sock, &fdRead);
                FD_SET((*ppList)->sock, &fdExcept);
            }
        }
        else
        {
            SocketRec *s;
            NetCritEnter(0);
            for (s = pState->sockets, iCount = 0; s != 0 && iCount < FD_SETSIZE; s = s->next, ++iCount)
            {
                FD_SET(s->sock, &fdRead);
                FD_SET(s->sock, &fdExcept);
            }
            NetCritLeave(0);
        }
        return select(iCount, &fdRead, 0, &fdExcept, &work.timeout);
    }
    else if (iOption == 'push')
    {
        if (pSocket != 0)
        {
            NetCritEnter(&pSocket->crit);
            if ((unsigned int)iData1 > sizeof(pSocket->recvBuf))
            {
                NetCritLeave(&pSocket->crit);
                return -1;
            }
            else
            {
                pSocket->recvLen = iData1;
                memcpy(pSocket->recvBuf, pData2, iData1);
                memcpy(&pSocket->recvAddr, pData3, sizeof(pSocket->recvAddr));
                unsigned int tick = NetTick();
                unsigned char *p = (unsigned char *)((sockaddr_in *)&pSocket->recvAddr)->sin_zero;
                p[3] = (unsigned char)tick;
                tick >>= 8;
                p[2] = (unsigned char)tick;
                tick >>= 8;
                p[1] = (unsigned char)tick;
                tick >>= 8;
                p[0] = (unsigned char)tick;
                NetCritLeave(&pSocket->crit);
                if (pSocket->callback != 0 && (pSocket->callMask & 2) != 0)
                {
                    pSocket->callback(pSocket, 0, pSocket->callRef);
                }
                return 0;
            }
        }
    }
    else if (iOption == 'radr')
    {
        int res = setsockopt(pSocket->sock, SOL_SOCKET, SO_REUSEADDR, (const char *)&iData1, sizeof(iData1));
        return SocketTranslateError(res, WSAGetLastError());
    }
    else if (iOption == 'sdcb')
    {
        SocketState *__restrict current = g_socketState;
        current->sendHook = (int(__cdecl *)(SocketRec *, int, const char *, int, const sockaddr *, void *))pData2;
        current->sendHookRef = pData3;
        return 0;
    }
    else if (iOption == 'vadd')
    {
        int i;
        for (i = 0; g_socketState->virtualPorts[i] != 0; ++i)
        {
        }
        if (i < 32)
        {
            g_socketState->virtualPorts[i] = (unsigned short)iData1;
            return 0;
        }
    }
    else if (iOption == 'vdel')
    {
        int i;
        for (i = 0; i < 32 && g_socketState->virtualPorts[i] != (unsigned short)iData1; ++i)
        {
        }
        if (i < 32)
        {
            g_socketState->virtualPorts[i] = 0;
            return 0;
        }
    }
    else if (iOption == 'xdns')
    {
        g_socketState->dnsRemap = iData1;
        return 0;
    }
    else if (iOption == 'xmap')
    {
        iData1 *= sizeof(g_socketState->addrMap[0]);
        if ((unsigned int)iData1 > sizeof(g_socketState->addrMap))
        {
            iData1 = sizeof(g_socketState->addrMap);
        }
        memcpy(g_socketState->addrMap, pData2, iData1);
        return 0;
    }
    else if (iOption == 'xnam')
    {
        iData1 *= sizeof(g_socketState->nameMap[0]);
        if ((unsigned int)iData1 > sizeof(g_socketState->nameMap))
        {
            iData1 = sizeof(g_socketState->nameMap);
        }
        memcpy(g_socketState->nameMap, pData2, iData1);
        return 0;
    }
    else if (iOption == '+xam')
    {
        for (iMapEntry = 0; iMapEntry < (int)(sizeof(g_socketState->addrMap) / sizeof(g_socketState->addrMap[0]));
             ++iMapEntry)
        {
            if (g_socketState->addrMap[iMapEntry].remap == 0)
            {
                memcpy(&g_socketState->addrMap[iMapEntry], pData2, sizeof(g_socketState->addrMap[0]));
                return iMapEntry;
            }
        }
    }
    else if (iOption == '+xnm')
    {
        for (iMapEntry = 0; iMapEntry < (int)(sizeof(g_socketState->nameMap) / sizeof(g_socketState->nameMap[0]));
             ++iMapEntry)
        {
            if (g_socketState->nameMap[iMapEntry].dnsName[0] == '\0')
            {
                memcpy(&g_socketState->nameMap[iMapEntry], pData2, sizeof(g_socketState->nameMap[0]));
                return iMapEntry;
            }
        }
    }
    else if (iOption == '-xam')
    {
        int iDelEntry = -1;
        if (pData2 != 0)
        {
            for (iMapEntry = 0; iMapEntry < (int)(sizeof(g_socketState->addrMap) / sizeof(g_socketState->addrMap[0]));
                 ++iMapEntry)
            {
                if (!memcmp(&g_socketState->addrMap[iMapEntry], pData2, sizeof(g_socketState->addrMap[0])))
                {
                    iDelEntry = iMapEntry;
                    break;
                }
            }
        }
        else if (iData1 >= 0 &&
                 (unsigned int)iData1 < (sizeof(g_socketState->addrMap) / sizeof(g_socketState->addrMap[0])))
        {
            iDelEntry = iData1;
        }
        if (iDelEntry != -1)
        {
            memset(&g_socketState->addrMap[iDelEntry], 0, sizeof(g_socketState->addrMap[0]));
            return iDelEntry;
        }
    }
    else if (iOption == '-xnm')
    {
        int iDelEntry = -1;
        if (pData2 != 0)
        {
            for (iMapEntry = 0; iMapEntry < (int)(sizeof(g_socketState->nameMap) / sizeof(g_socketState->nameMap[0]));
                 ++iMapEntry)
            {
                if (!memcmp(&g_socketState->nameMap[iMapEntry], pData2, sizeof(g_socketState->nameMap[0])))
                {
                    iDelEntry = iMapEntry;
                    break;
                }
            }
        }
        else if (iData1 >= 0 &&
                 (unsigned int)iData1 < (sizeof(g_socketState->nameMap) / sizeof(g_socketState->nameMap[0])))
        {
            iDelEntry = iData1;
        }
        if (iDelEntry != -1)
        {
            memset(&g_socketState->nameMap[iDelEntry], 0, sizeof(g_socketState->nameMap[0]));
            return iDelEntry;
        }
    }
    return -1;
}

// FUNCTION: 0x00449BE0
void SocketLookupFree(SocketLookupRec *lookup)
{
    SocketState *state = g_socketState;
    if (InterlockedExchange(&lookup->owner, 1))
        FESL::Free(lookup, 0x64736f63, state->memGroup);
}

// FUNCTION: 0x00449C20
int SocketLookupThread(SocketLookupRec *lookup)
{
    SocketState *state = g_socketState;
    hostent *host = gethostbyname(lookup->name);
    if (host)
    {
        unsigned char *p = (unsigned char *)host->h_addr_list[0];
        unsigned address = (p[0] << 24) | (p[1] << 16) | (p[2] << 8) | p[3];
        lookup->address = address;
        lookup->status = 1;
    }
    else
    {
        lookup->status = -1;
    }
    if (InterlockedExchange(&lookup->owner, 1))
        FESL::Free(lookup, 0x64736f63, state->memGroup);
    return 0;
}

static int SocketLookupDone(SocketLookupRec *lookup)
{
    return lookup->status;
}

// FUNCTION: 0x00449CA0
SocketLookupRec *SocketLookup(const char *name, int timeout)
{
    if (timeout < 0)
        return 0;
    SocketLookupRec *result = (SocketLookupRec *)FESL::Alloc(0x5c, 0x64736f63, g_socketState->memGroup);
    memset(result, 0, 0x5c);
    result->done = SocketLookupDone;
    result->release = SocketLookupFree;
    const char *p = name;
    while (*p && (*p == '.' || (*p >= '0' && *p <= '9')))
        ++p;
    if (!*p)
    {
        parse(result, name);
        result->owner = 1;
        return result;
    }
    *(Name64 *)result->name = *(const Name64 *)name;
    result->name[63] = 0;
    HANDLE thread = CreateThread(0, 0, (LPTHREAD_START_ROUTINE)SocketLookupThread, result, 0, (DWORD *)&timeout);
    if (thread)
        CloseHandle(thread);
    return result;
}

static __forceinline unsigned int GetAddr(sockaddr *a)
{
    unsigned char *p = (unsigned char *)a + 4;
    return (p[0] << 24) | (p[1] << 16) | (p[2] << 8) | p[3];
}

static __forceinline void SetAddr(sockaddr *a, unsigned int v)
{
    unsigned char *p = (unsigned char *)a + 4;
    p[3] = (unsigned char)v;
    v >>= 8;
    p[2] = (unsigned char)v;
    v >>= 8;
    p[1] = (unsigned char)v;
    v >>= 8;
    p[0] = (unsigned char)v;
}

// FUNCTION: 0x00449DD0
int SocketGetLocalAddress(sockaddr *out, int outlen, sockaddr *dest, int destlen)
{
    int len = destlen;
    SocketState *state = g_socketState;
    SocketState *volatile saved = state;
    if (outlen != destlen)
        return -1;
    if (dest->sa_family == AF_INET)
    {
        memcpy(out, dest, outlen);
        unsigned int addr = state->address;
        if (addr)
        {
            SetAddr(out, addr);
            return 0;
        }
        SetAddr(out, 0);
        SOCKET s = socket(AF_INET, SOCK_DGRAM, 0);
        if (s == INVALID_SOCKET)
            return 0;
        int localStorage[4];
        sockaddr &local = *(sockaddr *)localStorage;
        if (saved->version >= 0x200)
        {
            memset(&local, 0, sizeof(local));
            if (WSAIoctl(s, 0xc8000014, dest, len, &local, 16, (DWORD *)&outlen, 0, 0) < 0)
                WSAGetLastError();
            else
                ((sockaddr_in *)out)->sin_addr.S_un.S_addr = ((sockaddr_in *)&local)->sin_addr.S_un.S_addr;
            if (GetAddr(out) == 0x7f000001)
                ((sockaddr_in *)out)->sin_addr.S_un.S_addr = ((sockaddr_in *)dest)->sin_addr.S_un.S_addr;
        }
        if (!GetAddr(out))
        {
            if (connect(s, dest, len) == 0 && getsockname(s, &local, &outlen) == 0)
                ((sockaddr_in *)out)->sin_addr.S_un.S_addr = ((sockaddr_in *)&local)->sin_addr.S_un.S_addr;
        }
        if (!GetAddr(out))
        {
            struct
            {
                int x0;
                int x1;
                int x2;
                int x3;
                int x4;
                int x5;
                int x6;
                int x7;
                int x8;
                int x9;
                int x10;
                int x11;
                int x12;
                int x13;
                int x14;
                int x15;
                int x16;
                int x17;
                int x18;
                int x19;
                int x20;
                int x21;
                int x22;
                int x23;
                int x24;
                int x25;
                int x26;
                int x27;
                int x28;
                int x29;
                int x30;
                int x31;
                int x32;
                int x33;
                int x34;
                int x35;
                int x36;
                int x37;
                int x38;
                int x39;
                int x40;
                int x41;
                int x42;
                int x43;
                int x44;
                int x45;
                int x46;
                int x47;
                int x48;
                int x49;
                int x50;
                int x51;
                int x52;
                int x53;
                int x54;
                int x55;
                int x56;
                int x57;
                int x58;
                int x59;
                int x60;
                int x61;
                int x62;
                int x63;
            } hostname;
            gethostname((char *)&hostname, 256);
            hostent *host = gethostbyname((char *)&hostname);
            if (host)
                ((sockaddr_in *)out)->sin_addr.S_un.S_addr = *(int *)*host->h_addr_list;
        }
        closesocket(s);
        return 0;
    }
    memset(out, 0, outlen);
    return -3;
}

// FUNCTION: 0x00449FB0
int SocketDestroy(int flags)
{
    SocketState *state = g_socketState;
    if (!state)
    {
        return -1;
    }
    NetIdleDel((NetIdleCallback)SocketIdle, state);
    NetIdleSync();
    (volatile int &)state->running = 0;
    WSASetEvent(state->event);
    while (state->thread > 0)
    {
        Sleep(1);
    }
    while (state->sockets != 0)
    {
        SocketCloseInternal(state->sockets, 1);
    }
    SocketIdle(state);
    NetCritKill(&state->crit);
    CloseHandle(state->event);
    FESL::Free(state, 0x64736f63, state->memGroup);
    g_socketState = 0;
    NetLibDestroy();
    if (!flags)
    {
        WSACleanup();
    }
    return 0;
}
} // namespace DirtySDK
