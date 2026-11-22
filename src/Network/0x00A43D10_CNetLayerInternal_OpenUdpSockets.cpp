#include <winsock2.h>
#include <string.h>

extern int DAT_00b58e00;
extern int DAT_00b58de4;
extern int DAT_00b58de8;

namespace Multithreading {
class Task {
public:
    virtual ~Task();
};
class ThreadManager {
public:
    static ThreadManager* Get();
    bool QueueTask(Task* waiter, Task* task);
};
}

class ReceiveUDPTask : public Multithreading::Task {
public:
    char pad[0x20];
    ReceiveUDPTask(unsigned int socket, void* owner);
};

struct SockAddrIn {
    unsigned short family;
    unsigned short port;
    unsigned int addr;
    char zero[8];
};

class CNetLayerInternal {
public:
    int unk0;
    unsigned int sockets[8];
    unsigned int udpPort;
    unsigned int udpSecondPort;
    char pad1[0xccc - 0x2c];
    void* owner;
    char pad2[0xd10 - 0xcd0];
    int openUdpFlag;
    int OpenUdpSockets(int kind, unsigned int secondPort, unsigned int port, int flag);
    int CloseUdpSockets(int kind);
};

// FUNCTION: 0x00A43D10
int CNetLayerInternal::OpenUdpSockets(int kind, unsigned int secondPort, unsigned int port, int flag)
{
    Multithreading::Task* waiter;
    SockAddrIn local30;
    SockAddrIn local20;
    int pad[2];

    openUdpFlag = flag;
    if (kind == DAT_00b58e00 && sockets[DAT_00b58de4] == 0xffffffff && sockets[DAT_00b58de8] == 0xffffffff) {
        sockets[DAT_00b58de4] = socket(2, 2, 0);
        sockets[DAT_00b58de8] = sockets[DAT_00b58de4];
        if (sockets[DAT_00b58de4] != 0xffffffff && sockets[DAT_00b58de8] != 0xffffffff) {
            memset(&local30, 0, sizeof(local30));
            local30.family = 2;
            local30.addr = htonl(0);
            local30.port = htons((unsigned short)port);
            if (bind(sockets[DAT_00b58de4], (sockaddr*)&local30, 0x10) != -1) {
                waiter = new ReceiveUDPTask(sockets[DAT_00b58de4], owner);
                if (Multithreading::ThreadManager::Get()->QueueTask(waiter, 0)) {
                    struct { int len; int optval; } storage;
                    if (port == 0) {
                        storage.len = 0x10;
                        if (getsockname(sockets[DAT_00b58de4], (sockaddr*)&local30, &storage.len) == -1)
                            return CloseUdpSockets(kind), 0;
                        port = ntohs(local30.port);
                    }
                    { storage.optval = 1;
                    if (setsockopt(sockets[DAT_00b58de8], 0xffff, 0x20, (const char*)&storage.optval, 4) == -1)
                        return CloseUdpSockets(kind), 0;
                    }
                    {
                        if (secondPort == 0) {
                            storage.len = 0x10;
                            if (getsockname(sockets[DAT_00b58de8], (sockaddr*)&local20, &storage.len) == -1)
                                return CloseUdpSockets(kind), 0;
                            secondPort = ntohs(local20.port);
                        }
                        udpSecondPort = secondPort;
                        udpPort = port;
                        return 1;
                    }
                }
            }
        }
fail:
        CloseUdpSockets(kind);
    }
    return 0;
}

