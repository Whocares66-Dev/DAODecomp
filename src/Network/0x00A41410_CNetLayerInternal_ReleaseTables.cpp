#include <windows.h>
#include "CNetLayerBufferPool.h"  // verified class header (tools/adopt.py)



class CNetLayerInternal {
public:
    char pad0[0x2c];
    unsigned int endpointHighWater;
    char pad1[4];
    unsigned char* endpointKinds;
    unsigned int* endpointLastSeenTicks;
    void* endpointRecords;
    unsigned int* endpointPins;
    char pad2[0x86c - 0x44];
    CNetLayerBufferPool* bufferPool;
    void ReleaseTables();
};

// FUNCTION: 0x00A41410
void CNetLayerInternal::ReleaseTables()
{
    CNetLayerBufferPool* pool = bufferPool;
    if (pool != 0) {
        pool->~CNetLayerBufferPool();
        operator delete(pool);
    }
    if (endpointKinds != 0) {
        operator delete(endpointKinds);
    }
    if (endpointLastSeenTicks != 0) {
        operator delete(endpointLastSeenTicks);
    }
    if (endpointPins != 0) {
        operator delete(endpointPins);
    }
    if (endpointRecords != 0) {
        operator delete(endpointRecords);
    }
    endpointHighWater = 0;
}
