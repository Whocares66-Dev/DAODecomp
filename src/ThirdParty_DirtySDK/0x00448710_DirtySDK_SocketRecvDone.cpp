#include "DirtySDK/Socket.h"
#include "DirtySDK/Net.h"

namespace DirtySDK {

struct SocketRec {
    SocketRec* next;
    SocketRec* closedNext;
    int family;
    int type;
    int protocol;
    char pad14[0x2c];
    unsigned int callMask;
    unsigned int callLast;
    unsigned int callInterval;
    void* callRef;
    void (__cdecl* callback)(SocketRec*, int, void*);
    char pad54[0x4e];
    unsigned char recvAddr[4];
};

// FUNCTION: 0x00448710
static void SocketRecvDone(SocketRec* sock) {
    if (sock->type != 1) {
        unsigned int tick = NetTick();
        sock->recvAddr[3] = (unsigned char)tick;
        tick >>= 8;
        sock->recvAddr[2] = (unsigned char)tick;
        tick >>= 8;
        sock->recvAddr[1] = (unsigned char)tick;
        tick >>= 8;
        sock->recvAddr[0] = (unsigned char)tick;
    }
    if (sock->callLast != (unsigned int)-1 && sock->callback != 0 && (sock->callMask & 2) != 0) {
        sock->callLast = (unsigned int)-1;
        sock->callback(sock, 0, sock->callRef);
        sock->callLast = NetTick();
    }
}

void SocketClose(SocketRec* sock) {
    SocketRecvDone(sock);
}

}
