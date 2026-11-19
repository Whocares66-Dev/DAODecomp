#include <windows.h>
#include <string.h>

class CNetLayerInternal {
public:
    char pad0[0x30];
    unsigned int endpointCapacity;
    unsigned char* endpointKinds;
    unsigned int* endpointLastSeenTicks;
    void* endpointRecords;
    unsigned int* endpointPins;
    void PurgeIdleEndpoints(unsigned int idleSeconds);
};

unsigned int FUN_0041E870();

// FUNCTION: 0x00A41170
void CNetLayerInternal::PurgeIdleEndpoints(unsigned int idleSeconds)
{
    unsigned int limit = idleSeconds * 1000;
    unsigned int i = 0;
    if (endpointCapacity > 0) {
        unsigned int off = 0;
        do {
            if (endpointKinds[i] != 0 && endpointPins[i] == 0 &&
                FUN_0041E870() - endpointLastSeenTicks[i] >= limit) {
                endpointKinds[i] = 0;
                endpointLastSeenTicks[i] = 0;
                memset((char*)endpointRecords + off, 0, 16);
            }
            ++i;
            off += 0x10;
        } while (i < endpointCapacity);
    }
}
