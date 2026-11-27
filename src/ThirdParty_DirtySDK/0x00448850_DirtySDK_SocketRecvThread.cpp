#define WINSOCK_API_LINKAGE
#include <winsock2.h>
#include <windows.h>
#include <string.h>
#include "DirtySDK/Socket.h"
#include "DirtySDK/Net.h"

namespace DirtySDK {

struct NetCrit {
    int unk0;
    int unk4;
    int unk8;
    CRITICAL_SECTION crit;
};

struct SocketRec {
    SocketRec* next;
    SocketRec* closedNext;
    int family;
    int type;
    int protocol;
    unsigned char pad14[2];
    unsigned char unk16;
    unsigned char pad17;
    SOCKET sock;
    char pad1c[0x24];
    unsigned int callMask;
    unsigned int callLast;
    unsigned int callInterval;
    void* callRef;
    void (__cdecl* callback)(SocketRec*, int, void*);
    WSAOVERLAPPED overlapped;
    NetCrit crit;
    int lastError;
    int recvAddrLen;
    DWORD recvFlags;
    unsigned char recvPending;
    unsigned char pad99;
    sockaddr recvAddr;
    unsigned char padAA[2];
    int recvLen;
    char recvBuf[0x4f0];
};

struct SocketState {
    SocketRec* sockets;
    SocketRec* closed;
    char pad08[0x1044];
    unsigned int memgroup;
    char pad1050[8];
    volatile int running;
    volatile int thread;
    WSAEVENT event;
    NetCrit crit;
};

extern SocketState* g_socketState;

static void SocketRecvDone(SocketRec* sock) {
    if (sock->type != 1) {
        unsigned int tick = NetTick();
        unsigned char* p = (unsigned char*)&sock->recvAddr + 8;
        p[3] = (unsigned char)tick;
        tick >>= 8;
        p[2] = (unsigned char)tick;
        tick >>= 8;
        p[1] = (unsigned char)tick;
        tick >>= 8;
        p[0] = (unsigned char)tick;
    }
    if (sock->callLast != (unsigned int)-1 && sock->callback != 0 && (sock->callMask & 2) != 0) {
        sock->callLast = (unsigned int)-1;
        sock->callback(sock, 0, sock->callRef);
        sock->callLast = NetTick();
    }
}

static int SocketRecvPost(SocketRec* sock) {
    WSABUF wsaBuf;
    int result = 0;
    if (sock->recvLen == 0 && sock->recvPending != 1 && sock->unk16 != 1) {
        wsaBuf.buf = sock->recvBuf;
        wsaBuf.len = sizeof(sock->recvBuf);
        sock->recvFlags = 0;
        int rc;
        if (sock->type == 2) {
            sock->recvAddrLen = sizeof(sock->recvAddr);
            rc = WSARecvFrom(sock->sock, &wsaBuf, 1, (LPDWORD)&sock->recvLen, &sock->recvFlags,
                             &sock->recvAddr, &sock->recvAddrLen, &sock->overlapped, 0);
        } else {
            rc = WSARecv(sock->sock, &wsaBuf, 1, (LPDWORD)&sock->recvLen, &sock->recvFlags,
                         &sock->overlapped, 0);
        }
        if (rc != 0) {
            sock->recvLen = rc;
            sock->lastError = WSAGetLastError();
            if (sock->lastError == WSA_IO_PENDING) {
                sock->recvPending = 1;
            }
        } else {
            result = sock->recvLen;
            if (result > 0) {
                SocketRecvDone(sock);
            }
        }
        return result;
    }
    return 0;
}

// FUNCTION: 0x00448850
void __cdecl SocketRecvThread() {
    SocketState* state = g_socketState;
    volatile int* life = &g_socketState->thread;
    WSAEVENT events[64];
    *life = 1;
    memset(events, 0, sizeof(events));
    while (state->running != 0) {
        NetCritEnter(0);
        SocketRec* sock = state->sockets;
        events[0] = state->event;
        int count = 1;
        while (sock != 0 && count < 64) {
            if (sock->type == 2 || sock->type == 3) {
                NetCritEnter(&sock->crit);
                if (sock->recvLen <= 0) {
                    events[count++] = sock->overlapped.hEvent;
                    if (sock->recvPending == 1) {
                        if (WSAGetOverlappedResult(sock->sock, &sock->overlapped, (LPDWORD)&sock->recvLen, FALSE, &sock->recvFlags) == TRUE) {
                            sock->recvPending = 0;
                            SocketRecvDone(sock);
                        } else if (WSAGetLastError() != WSA_IO_INCOMPLETE) {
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
        if (idx >= 0 && idx < count) {
            NetCritEnter(0);
            int found = 0;
            for (sock = state->sockets; sock != 0; sock = sock->next) {
                if (sock->overlapped.hEvent == events[idx]) {
                    found = 1;
                    break;
                }
            }
            if (idx == 0 || found == 1) {
                WSAResetEvent(events[idx]);
            }
            NetCritLeave(0);
        }
    }
    *life = 0;
}

}
