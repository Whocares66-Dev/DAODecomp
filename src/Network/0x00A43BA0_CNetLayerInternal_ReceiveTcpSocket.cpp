#include <winsock2.h>
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
class CNetLayerInternal {
public:
    char pad0[0xcd0];
    unsigned int tcpSockets[8];
    int tcpStates[8];
    int ReceiveTcpSocket(int* socketIndex, char** buffer, int* size);
};
// FUNCTION: 0x00A43BA0
int CNetLayerInternal::ReceiveTcpSocket(int* socketIndex, char** buffer, int* size)
{
    fd_set sockets;
    sockets.fd_count = 0;
    if (tcpStates[*socketIndex] == 1) {
        sockets.fd_array[0] = tcpSockets[*socketIndex];
        sockets.fd_count = 1;
    }
    if (select(*socketIndex + 1, &sockets, 0, 0, 0) == -1)
        return -1;
    if (__WSAFDIsSet(tcpSockets[*socketIndex], &sockets) == 1) {
        int result = recv(tcpSockets[*socketIndex], *buffer, *size, 0);
        if (result == 0) { _ReadWriteBarrier(); return -1; } if (result == -1) { _ReadWriteBarrier(); return -1; }
        if (result > 0) { *size = result; return 1; }
    }
    return 0;
}



