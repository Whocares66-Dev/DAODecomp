#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <string.h>
#include "DirtySDK/Socket.h"
#include "DirtySDK/Net.h"

typedef unsigned int SOCKET;
#define INVALID_SOCKET (SOCKET)(~0)

struct sockaddr {
    unsigned short sa_family;
    char sa_data[14];
};

extern "C" {
int __stdcall recv(SOCKET, char*, int, int);
int __stdcall recvfrom(SOCKET, char*, int, int, sockaddr*, int*);
int __stdcall WSAGetLastError(void);
int __stdcall WSASetEvent(HANDLE);
}

namespace DirtySDK {

struct NetCrit {
    DWORD owner;
    int count;
    LONG flag;
    CRITICAL_SECTION section;
};

struct SocketRec {
    SocketRec* next;
    SocketRec* closedNext;
    int family;
    int type;
    int protocol;
    char opened;
    char pad15[3];
    SOCKET sock;
    char pad1c[0x68 - 0x1c];
    NetCrit crit;
    int recvErr;
    char pad90[0x9a - 0x90];
    sockaddr recvAddr;
    int recvLen;
    char recvBuf[1];
};

struct SocketState {
    char pad0[0x1060];
    HANDLE event;
};

extern SocketState* g_socketState;

static int SocketTranslateError(int result, int err) {
    if (result < 0) {
        if (err == 0x2733 || err == 0x3e5) {
            result = 0;
        } else if (err == 0x2743 || err == 0x2751) {
            result = -5;
        } else if (err == 0x2749) {
            result = -2;
        } else if (err == 0x274d) {
            result = -6;
        } else if (err == 0x2726) {
            result = -11;
        } else if (err == 0x2746) {
            result = -13;
        } else {
            result = -7;
        }
    }
    return result;
}

// FUNCTION: 0x00448F60
int __cdecl SocketRecvfrom(SocketRec* sock, char* buffer, int length, int flags, sockaddr* from, int* fromLength) {
    SocketState* state = g_socketState;
    int result;
    int err;

    if (sock->type != 2 && sock->type != 3) {
        SOCKET s = sock->sock;
        if (s == INVALID_SOCKET) {
            return -11;
        }
        if (from != 0) {
            result = recvfrom(s, buffer, length, 0, from, fromLength);
            if (result > 0) {
                unsigned int tick = NetTick();
                unsigned char* p = (unsigned char*)from;
                p[11] = (unsigned char)tick;
                tick >>= 8;
                p[10] = (unsigned char)tick;
                tick >>= 8;
                p[9] = (unsigned char)tick;
                tick >>= 8;
                p[8] = (unsigned char)tick;
            }
        } else {
            result = recv(s, buffer, length, 0);
        }
        err = WSAGetLastError();
    } else {
        NetCritEnter(&sock->crit);
        result = sock->recvLen;
        if (result != 0 && length > 0) {
            if (from != 0) {
                *from = sock->recvAddr;
                *fromLength = sizeof(sockaddr);
            }
            if (result > 0) {
                if (result > length) {
                    result = length;
                }
                memcpy(buffer, sock->recvBuf, result);
                sock->recvErr = 0;
            }
            sock->recvLen = 0;
        }
        if (sock->recvErr != 0x3e5) {
            sock->recvErr = 0;
            WSASetEvent(state->event);
        }
        err = sock->recvErr;
        NetCritLeave(&sock->crit);
    }

    if (result == 0) {
        return -1;
    }
    return SocketTranslateError(result, err);
}

}
