class CNetLayerInternal {
public:
    char pad0[0x30];
    unsigned int endpointCapacity;
    unsigned char* endpointKinds;
    char pad1[0x40 - 0x38];
    unsigned int* endpointPins;
    int SetEndpointPin(unsigned int endpointId, int pinned);
};

// FUNCTION: 0x00A41120
int CNetLayerInternal::SetEndpointPin(unsigned int endpointId, int pinned)
{
    if (endpointId < endpointCapacity) {
        if (endpointKinds[endpointId] != 0 && pinned == 1) {
            endpointPins[endpointId] = 1;
            return 1;
        }
        if (pinned == 0) {
            endpointPins[endpointId] = 0;
            return 1;
        }
    }
    return 0;
}
