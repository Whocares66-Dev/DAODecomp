#include <winsock2.h>
#include <windows.h>
#include <string.h>

#include "Multithreading/Mutex.h"

class CNetLayerInternal {
public:
    char pad0[0x24];
    unsigned int udpPort;
    unsigned int udpSecondPort;
    unsigned int endpointHighWater;
    unsigned int endpointCapacity;
    unsigned char* endpointKinds;
    unsigned int* endpointLastSeenTicks;
    sockaddr_in* endpointRecords;
    unsigned int* endpointPins;
    int localAddressesFilled;
    int localAddressCount;
    char pad1[0x84c - 0x4c];
    Multithreading::Mutex endpointMutex;
    int FindOrAddEndpoint(int kind, void* address, int unused, unsigned int port);
};

// FUNCTION: 0x00A40C00
int CNetLayerInternal::FindOrAddEndpoint(int kind, void* address, int unused, unsigned int port)
{
    const unsigned int noEndpoint = static_cast<unsigned int>(-3);
    unsigned int index;
    unsigned int slot = noEndpoint;
    Multithreading::Mutex* mutex = &endpointMutex;

    mutex->Lock(-1);
    index = 0;
    do {
        if (slot == noEndpoint && endpointKinds[index] == 0)
            slot = index;

        if (endpointKinds[index] == 1 && kind == 1) {
            int comparison = memcmp(address, &endpointRecords[index].sin_addr,
                                    sizeof(endpointRecords->sin_addr));
            if (comparison >= 0 && comparison == 0 && port == endpointRecords[index].sin_port) {
                mutex->Unlock();
                return index;
            }
        }
        ++index;
    } while (index <= endpointHighWater);

    if (slot == noEndpoint) {
        unsigned int capacity = endpointCapacity + 4;
        unsigned char* kinds = new unsigned char[capacity];
        unsigned int* ticks = new unsigned int[capacity];
        unsigned int* pins = new unsigned int[capacity];
        sockaddr_in* records = new sockaddr_in[capacity];

        memcpy(kinds, endpointKinds, endpointCapacity);
        memcpy(ticks, endpointLastSeenTicks, endpointCapacity * sizeof(*ticks));
        memcpy(pins, endpointPins, endpointCapacity * sizeof(*pins));
        memcpy(records, endpointRecords, endpointCapacity * sizeof(*records));

        slot = endpointCapacity;
        if (slot < capacity) {
            sockaddr_in* record = records + slot;
            do {
                kinds[slot] = 0;
                ticks[slot] = 0;
                pins[slot] = 0;
                *record = sockaddr_in();
                ++slot;
                ++record;
            } while (slot < capacity);
        }

        delete[] endpointKinds;
        endpointKinds = kinds;
        delete[] endpointLastSeenTicks;
        endpointLastSeenTicks = ticks;
        delete[] endpointPins;
        endpointPins = pins;
        delete[] endpointRecords;
        slot = endpointCapacity;
        endpointRecords = records;
        endpointCapacity = capacity;
    }

    if (slot != noEndpoint) {
        if (kind == 1) {
            endpointKinds[slot] = 1;
            memcpy(&endpointRecords[slot].sin_addr, address, sizeof(endpointRecords->sin_addr));
            endpointRecords[slot].sin_port = static_cast<unsigned short>(port);
        }
        for (unsigned int i = slot; i < endpointCapacity; ++i) {
            if (endpointHighWater < i)
                endpointHighWater = i;
            if (endpointKinds[i] == 0)
                break;
        }
        mutex->Unlock();
        return slot;
    }

    mutex->Unlock();
    return -3;
}
