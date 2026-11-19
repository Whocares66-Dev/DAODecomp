#include <winsock2.h>
#include <windows.h>

extern int DAT_00B58E00;
extern int DAT_00B58E08;
extern unsigned int DAT_00B58DF4;

class CNetLayerInternal {
public:
    char pad0[0x24];
    unsigned int udpPort;
    unsigned int udpSecondPort;
    char pad1[0x30 - 0x28 - 4];
    unsigned int endpointCapacity;
    void* endpointRecords;
    unsigned int* endpointPins;
    int localAddressesFilled;
    int localAddressCount;
    int FindOrAddEndpoint(int kind, void* address, int unused, unsigned short port);
    void QueueReceivedDatagram(void* data, int size, unsigned int endpointId);
    int ReceiveDatagram(int kind, int socket, int unused, int consume);
};

// FUNCTION: 0x00A43900
int CNetLayerInternal::ReceiveDatagram(int kind, int socket, int unused, int consume)
{
    unsigned short port;
    int size;
    unsigned int endpointId;
    int local_3d8;
    sockaddr local_3d4;
    char local_3c4[960];

    local_3d4.sa_family = 0;
    *(unsigned short*)local_3d4.sa_data = 0;
    if (kind != DAT_00B58E00)
        return 0;
    local_3d8 = 0x10;
    size = recvfrom(socket, local_3c4, DAT_00B58E08,
                    ((consume != 0 ? -1 : 0) & 0xfffffffe) + 2, &local_3d4, &local_3d8);
    if (size == -1 || kind != DAT_00B58E00)
        return 0;
    port = ntohs(*(unsigned short*)(local_3d4.sa_data));
    endpointId = FindOrAddEndpoint(kind, local_3d4.sa_data + 2, 0, port);
    if (endpointId != DAT_00B58DF4) {
        QueueReceivedDatagram(local_3c4, size, endpointId);
    }
    return 0;
}
