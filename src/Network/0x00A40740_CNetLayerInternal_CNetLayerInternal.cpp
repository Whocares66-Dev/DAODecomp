#include <intrin.h>

namespace Multithreading {
class Mutex {
public:
    int pad[8];
    Mutex(bool recursive, int unused);
    ~Mutex();
};
}

class CNetLayerBufferPool {
public:
    char pad[0x438];
    CNetLayerBufferPool();
};

struct EndpointRecord {
    int a, b, c, d;
};

extern unsigned short DAT_00B58EA8;

class CNetLayerInternal {
public:
    int winsockStarted;
    unsigned int sockets[8];
    unsigned int udpPort;
    unsigned int udpSecondPort;
    unsigned int endpointHighWater;
    unsigned int endpointCapacity;
    unsigned char* endpointKinds;
    unsigned int* endpointLastSeenTicks;
    void* endpointRecords;
    unsigned int* endpointPins;
    int localAddressesFilled;
    int localAddressCount;
    char pad0[0x84c - 0x4c];
    Multithreading::Mutex endpointMutex;
    CNetLayerBufferPool* bufferPool;
    int reading;
    unsigned short readCurrentId;
    unsigned short readNextId;
    Multithreading::Mutex resolveMutex;
    void* resolveRequest;
    char pad1[0xccc - 0x89c];
    void* owner;
    char pad2[0xd10 - 0xcd0];
    int openUdpFlag;

    CNetLayerInternal(void* owner);
    void StartWinSock();
};

// FUNCTION: 0x00A40740
CNetLayerInternal::CNetLayerInternal(void* owner)
    : endpointMutex(true, 0), resolveMutex(true, 0)
{
    endpointCapacity = 8;
    this->owner = owner;


    endpointHighWater = 0;
    localAddressesFilled = 0;
    localAddressCount = 0;

    for (int i = 0; i < 8; ++i) sockets[i] = -1;

    endpointKinds = new unsigned char[*(volatile unsigned int*)&endpointCapacity];
    endpointLastSeenTicks = new unsigned int[endpointCapacity];
    endpointPins = new unsigned int[endpointCapacity];
    endpointRecords = new EndpointRecord[endpointCapacity];
    unsigned int i = 0;
    if (i < endpointCapacity) {
        int off = 0;
        do {
            endpointKinds[i] = 0;
            endpointLastSeenTicks[i] = 0;
            endpointPins[i] = 0;
            EndpointRecord* r = (EndpointRecord*)((char*)endpointRecords + off);
            *r = EndpointRecord();
            ++i;
            off += 16;
        } while (i < endpointCapacity);
    }
    endpointHighWater = 0;
    StartWinSock();
    bufferPool = new CNetLayerBufferPool();
    reading = 0;
    readCurrentId = DAT_00B58EA8;
    readNextId = DAT_00B58EA8;
    openUdpFlag = -1;
}






