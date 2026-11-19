class CNetLayerInternal {
public:
    char pad0[0x30];
    unsigned int endpointCapacity;
    unsigned char* endpointKinds;
    int unk38;
    void* endpointRecords;
    int GetEndpointAddress(unsigned int endpointId, int* outKind, void** outAddress, void* unused, unsigned int* outPort);
};

// FUNCTION: 0x00A40F30
int CNetLayerInternal::GetEndpointAddress(unsigned int endpointId, int* outKind, void** outAddress, void* unused, unsigned int* outPort)
{
    if (endpointId < endpointCapacity && endpointKinds[endpointId] != 0 && endpointKinds[endpointId] == 1) {
        *outKind = 1;
        **(unsigned int**)outAddress = *(unsigned int*)((char*)endpointRecords + endpointId * 16 + 4);
        *outPort = *(unsigned short*)((char*)endpointRecords + endpointId * 16 + 2);
        return 1;
    }
    return 0;
}
