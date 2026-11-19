#include <winsock2.h>

class CNetLayerInternal {
public:
    char pad0[0xcd0];
    unsigned int tcpSockets[8];
    int tcpStates[8];
    int CloseTcpSocket(unsigned int index);
};

// FUNCTION: 0x00A43CC0
int CNetLayerInternal::CloseTcpSocket(unsigned int index)
{
    if (tcpStates[index] == 0 || index > 7) {
        return 0;
    }
    closesocket(tcpSockets[index]);
    tcpStates[index] = 0;
    return 1;
}
