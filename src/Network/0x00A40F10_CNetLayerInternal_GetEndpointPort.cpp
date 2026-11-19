#include <windows.h>

class CNetLayerInternal {
public:
    char pad0[0x30];
    unsigned int endpointCapacity;
    char pad1[0x8];
    void* endpointRecords;
    int GetEndpointPort(unsigned int endpointId);
};

// FUNCTION: 0x00A40F10
int CNetLayerInternal::GetEndpointPort(unsigned int endpointId)
{
    if (endpointId < endpointCapacity) {
        return *(unsigned short*)((char*)endpointRecords + endpointId * 0x10 + 2);
    }
    return -1;
}
