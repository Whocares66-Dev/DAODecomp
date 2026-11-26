#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "DirtySDK/Socket.h"
#include "DirtySDK/Net.h"

typedef unsigned int SOCKET;
#define INVALID_SOCKET (SOCKET)(~0)

extern "C" {
int __stdcall WSASetEvent(HANDLE);
int __stdcall WSACloseEvent(HANDLE);
int __stdcall WSACleanup(void);
int __stdcall shutdown(SOCKET, int);
int __stdcall closesocket(SOCKET);
}

namespace FESL {
void Free(void* p, unsigned tag, unsigned value);
}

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

// FUNCTION: 0x00449FB0
int SocketDestroy(int flags) {
    SocketState* state = g_socketState;
    if (!state) {
        return -1;
    }
    NetIdleDel((void*)SocketIdle, state);
    NetIdleSync();
    state->running = 0;
    WSASetEvent(state->event);
    while (state->thread > 0) {
        Sleep(1);
    }
    while (state->sockets != 0) {
        SocketCloseInternal(state->sockets, 1);
    }
    SocketIdle(state);
    NetCritKill(&state->crit);
    CloseHandle(state->event);
    FESL::Free(state, 0x64736f63, state->memgroup);
    g_socketState = 0;
    NetLibDestroy();
    if (!flags) {
        WSACleanup();
    }
    return 0;
}

}
