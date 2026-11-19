#include <winsock2.h>

class CNetLayerInternal {
public:
    char pad0[0xcd0];
    unsigned int tcpSockets[8];
    int tcpStates[8];
    int SendTcpSocket(unsigned int index, void* data, int size);
};

// FUNCTION: 0x00A43C80
int CNetLayerInternal::SendTcpSocket(unsigned int index, void* data, int size)
{
    if (tcpStates[index] != 0 && index <= 7) {
        return send(tcpSockets[index], (const char*)data, size, 0) == size;
    }
    return 0;
}
