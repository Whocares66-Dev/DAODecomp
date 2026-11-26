#define WINSOCK_API_LINKAGE
#include <winsock2.h>
#include <windows.h>
#include "DirtySDK/Socket.h"
#include "DirtySDK/Net.h"

namespace DirtySDK {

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
    char pad68[0x24];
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

// FUNCTION: 0x00448770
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

void SocketClose(SocketRec* sock) {
    SocketRecvPost(sock);
}

}
