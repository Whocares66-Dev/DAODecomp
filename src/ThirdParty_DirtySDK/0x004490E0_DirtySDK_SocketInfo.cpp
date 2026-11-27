// FLAGS: /O2 /Ob1 /Oy /GS- /EHsc /Gy /GF /MT /GR
#define WINSOCK_API_LINKAGE
// Selector query on a socket record (or on the library when sock is null): bind, maxp, xmap, xnam, prot, conn, peer, stat.
#include <string.h>
#include <winsock2.h>
#include "DirtySDK/Socket.h"
#include "DirtySDK/Net.h"

namespace DirtySDK {

struct SocketRec {
    SocketRec* next;
    char pad04[0x0c];
    int prot;
    char state;
    char pad15;
    unsigned char mode;
    char pad17;
    SOCKET handle;
    char pad1C[0x20];
    unsigned char portLo;
    unsigned char portHi;
};

struct SocketState {
    SocketRec* head;
    char pad04[4];
    char xmap[0x280];
    char xnam[0xd80];
};

extern SocketState* g_socketState;

static int SocketTranslateError(int result, int error)
{
    if (result < 0) {
        if (error == 0x2733 || error == 0x3e5)
            result = 0;
        else if (error == 0x2743 || error == 0x2751)
            result = -5;
        else if (error == 0x2749)
            result = -2;
        else if (error == 0x274d)
            result = -6;
        else if (error == 0x2726)
            result = -11;
        else
            result = (error != 0x2746) ? -7 : -13;
    }
    return result;
}

int __cdecl SocketInfo(SocketRec* sock, int selector, int value, void* buffer, int length);

static __forceinline int SocketInfoGlobal(SocketState* state, timeval* tv, int selector, int value, void* buffer, int& count)
{
    if (selector == 'bind') {
        int result = -1;
        NetCritEnter(0);
        for (SocketRec* sock = state->head; sock != 0; sock = sock->next) {
            SocketInfo(sock, 'bind', 0, tv, 16);
            if (((((unsigned char*)tv)[2] << 8) | ((unsigned char*)tv)[3]) == value) {
                *(SocketRec**)buffer = sock;
                result = 0;
            }
        }
        NetCritLeave(0);
        return result;
    }
    if (selector == 'maxp')
        return 0x4f0;
    if (selector == 'xmap') {
        if (buffer != 0 && count > 0) {
            if ((unsigned)count > 0x280)
                count = 0x280;
            memcpy(buffer, state->xmap, count);
            return 0;
        }
    } else if (selector == 'xnam') {
        if (buffer != 0 && count > 0) {
            if ((unsigned)count > 0xd80)
                count = 0xd80;
            memcpy(buffer, state->xnam, count);
            return 0;
        }
    }
    return -1;
}

static __forceinline int SocketInfoRec(int selector, SocketRec* sock, void* buffer, int& length)
{
    timeval tv[2];
    struct { int a, b, c, d; } peer;
    fd_set ex;
    fd_set wr;
    if (selector == 'bind') {
        if (sock->mode == 1) {
            sockaddr_in* a = (sockaddr_in*)buffer;
            a->sin_port = 0;
            a->sin_family = 2;
            a->sin_addr.s_addr = 0;
            ((int*)buffer)[2] = 0;
            ((int*)buffer)[3] = 0;
            ((unsigned char*)buffer)[2] = sock->portHi;
            ((unsigned char*)buffer)[3] = sock->portLo;
            return 0;
        }
        getsockname(sock->handle, (sockaddr*)buffer, &length);
        return 0;
    }
    if (selector == 'prot')
        return sock->prot;
    SOCKET s = sock->handle;
    if (s == (SOCKET)-1)
        return -7;
    if (selector == 'conn' || selector == 'peer') {
        getpeername(s, (sockaddr*)buffer, &length);
        return 0;
    }
    if (selector == 'stat') {
        if (sock->state == 0) {
            wr.fd_count = 1;
            ex.fd_count = 1;
            tv[0].tv_usec = 0;
            tv[0].tv_sec = 0;
            wr.fd_array[0] = s;
            ex.fd_array[0] = s;
            int n = select(1, 0, &wr, &ex, tv);
            if (n != 0) {
                if (ex.fd_count > 0)
                    sock->state = -1;
                else if (wr.fd_count > 0)
                    sock->state = 1;
            }
        }
        if (sock->state > 0) {
            length = 16;
            int r = getpeername(sock->handle, (sockaddr*)&peer, &length);
            int e = WSAGetLastError();
            if (SocketTranslateError(r, e) == -2)
                sock->state = -1;
        }
        return sock->state;
    }
    return -1;
}

// FUNCTION: 0x004490E0
int __cdecl SocketInfo(SocketRec* sock, int selector, int value, void* buffer, int length)
{
    SocketState* state = g_socketState;
    int count = length;
    if (buffer)
        memset(buffer, 0, count);
    timeval tv[2];
    struct { int a, b, c, d; } peer;
    fd_set ex;
    fd_set wr;
    if (!sock)
        return SocketInfoGlobal(state, tv, selector, value, buffer, count);

    if (selector == 'bind') {
        if (sock->mode == 1) {
            sockaddr_in* a = (sockaddr_in*)buffer;
            a->sin_port = 0;
            a->sin_family = 2;
            a->sin_addr.s_addr = 0;
            ((int*)buffer)[2] = 0;
            ((int*)buffer)[3] = 0;
            ((unsigned char*)buffer)[2] = sock->portHi;
            ((unsigned char*)buffer)[3] = sock->portLo;
            return 0;
        }
        getsockname(sock->handle, (sockaddr*)buffer, &length);
        return 0;
    }
    if (selector == 'prot')
        return sock->prot;
    SOCKET s = sock->handle;
    if (s == (SOCKET)-1)
        return -7;
    if (selector == 'conn' || selector == 'peer') {
        getpeername(s, (sockaddr*)buffer, &length);
        return 0;
    }
    if (selector == 'stat') {
        if (sock->state == 0) {
            wr.fd_count = 1;
            ex.fd_count = 1;
            tv[0].tv_usec = 0;
            tv[0].tv_sec = 0;
            wr.fd_array[0] = s;
            ex.fd_array[0] = s;
            int n = select(1, 0, &wr, &ex, tv);
            if (n != 0) {
                if (ex.fd_count > 0)
                    sock->state = -1;
                else if (wr.fd_count > 0)
                    sock->state = 1;
            }
        }
        if (sock->state > 0) {
            length = 16;
            int r = getpeername(sock->handle, (sockaddr*)&peer, &length);
            int e = WSAGetLastError();
            if (SocketTranslateError(r, e) == -2)
                sock->state = -1;
        }
        return sock->state;
    }
    return -1;
}
}
