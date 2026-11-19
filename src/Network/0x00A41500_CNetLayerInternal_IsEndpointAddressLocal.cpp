#include <windows.h>

class CNetLayerInternal {
public:
    char pad0[0x30];
    unsigned int endpointCapacity;
    unsigned char* endpointKinds;
    int unk38;
    void* endpointRecords;
    int IsLocalAddress(int kind, void* address, int unused);
    int IsEndpointAddressLocal(unsigned int endpointId);
};

// FUNCTION: 0x00A41500
int CNetLayerInternal::IsEndpointAddressLocal(unsigned int endpointId)
{
    if (endpointId < endpointCapacity && endpointKinds[endpointId] != 0 &&
        endpointKinds[endpointId] == 1) {
        return IsLocalAddress(1, (char*)endpointRecords + endpointId * 0x10 + 4, 0);
    }
    return 0;
}
