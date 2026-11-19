class CNetLayerInternal {
public:
    char pad0[0x30];
    unsigned int endpointCapacity;
    char pad1[0x40 - 0x34];
    void** endpointPins;
    void ClearEndpointPins();
};

// FUNCTION: 0x00A410F0
void CNetLayerInternal::ClearEndpointPins()
{
    for (unsigned int i = 0; i < endpointCapacity; ++i)
        endpointPins[i] = 0;
}
