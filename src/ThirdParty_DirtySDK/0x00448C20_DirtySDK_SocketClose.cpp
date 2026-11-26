#define WINSOCK_API_LINKAGE
#include <winsock2.h>
#include <windows.h>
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
    unsigned char unk14;
    unsigned char pad15[3];
    SOCKET sock;
    char pad1c[0x48];
    HANDLE event;
    NetCrit crit;
};

struct SocketState {
    SocketRec* sockets;
    SocketRec* closed;
    char pad08[0x1044];
    unsigned int memgroup;
    char pad1050[8];
    volatile int running;
    volatile int thread;
    HANDLE event;
    NetCrit crit;
};

extern SocketState* g_socketState;

static int SocketCloseInternal(SocketRec* sock, int shutdownFlag) {
    SocketState* state = g_socketState;
    unsigned char found = 0;
    NetCritEnter(0);
    SocketRec** pp = &state->sockets;
    while (*pp != 0) {
        if (*pp == sock) {
            *pp = sock->next;
            found = 1;
            break;
        }
        pp = &(*pp)->next;
    }
    NetCritLeave(0);
    if (!found) {
        return -1;
    }
    NetIdleSync();
    NetCritEnter(0);
    WSASetEvent(state->event);
    NetCritEnter(&state->crit);
    NetCritKill(&sock->crit);
    WSACloseEvent(sock->event);
    sock->event = 0;
    NetCritLeave(&state->crit);
    NetCritLeave(0);
    if (shutdownFlag == 1 && sock->sock != INVALID_SOCKET) {
        shutdown(sock->sock, 2);
        closesocket(sock->sock);
    }
    sock->sock = INVALID_SOCKET;
    sock->unk14 = 0;
    NetCritEnter(0);
    sock->closedNext = state->closed;
    state->closed = sock;
    NetCritLeave(0);
    return 0;
}

// FUNCTION: 0x00448C20
void SocketClose(SocketRec* sock) {
    SocketCloseInternal(sock, 1);
}

void SocketClose_Caller(SocketRec* sock) {
    SocketCloseInternal(sock, 0);
}

}
