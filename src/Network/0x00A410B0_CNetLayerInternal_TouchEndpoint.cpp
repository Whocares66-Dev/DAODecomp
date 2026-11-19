#include <windows.h>

DWORD FUN_0041E870();

class CNetLayerInternal {
public:
    char pad0[0x30];
    unsigned int endpointCapacity;
    unsigned char* endpointKinds;
    unsigned int* endpointLastSeenTicks;
    int TouchEndpoint(unsigned int endpointId);
};

// FUNCTION: 0x00A410B0
int CNetLayerInternal::TouchEndpoint(unsigned int endpointId)
{
    if (endpointId < endpointCapacity && endpointKinds[endpointId] != 0) {
        endpointLastSeenTicks[endpointId] = FUN_0041E870();
        return 1;
    }
    return 0;
}
