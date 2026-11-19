#include <winsock2.h>
#include <windows.h>

class CNetLayerInternal {
public:
    char pad0[0x10];
    unsigned int socket10;
    char pad1[0x30 - 0x14];
    unsigned int endpointCapacity;
    unsigned char* endpointKinds;
    int unk38;
    void* endpointRecords;
    int SendDatagram(int endpointId, void* data, unsigned int size, int kind, unsigned short port);
};

// FUNCTION: 0x00A40920
int CNetLayerInternal::SendDatagram(int endpointId, void* data, unsigned int size, int kind, unsigned short port)
{
    sockaddr sa;
    if (endpointId == -1 && kind == 1) {
        sa.sa_family = 2;
        *(unsigned short*)&sa.sa_data[0] = htons(port);
        *(unsigned int*)&sa.sa_data[2] = htonl(0xffffffff);
        int r = sendto(socket10, (const char*)data, size, 0, &sa, 16);
        return r != -1;
    }
    if ((unsigned int)endpointId < endpointCapacity && endpointKinds[endpointId] == 1) {
        sa.sa_family = 2;
        *(unsigned short*)&sa.sa_data[0] = htons(*(unsigned short*)((char*)endpointRecords + endpointId * 0x10 + 2));
        *(unsigned int*)&sa.sa_data[2] = *(unsigned int*)((char*)endpointRecords + endpointId * 0x10 + 4);
        int r = sendto(socket10, (const char*)data, size, 0, &sa, 16);
        return r != -1;
    }
    return 0;
}
