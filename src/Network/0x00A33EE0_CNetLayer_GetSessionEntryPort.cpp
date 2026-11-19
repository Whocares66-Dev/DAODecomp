class CNetLayerInternal {
public:
    int GetEndpointPort(unsigned int endpointId);
};

struct CNetLayerData {
    int pad0[2];
    CNetLayerInternal* internal;
};

struct CNetLayerSessionListEntry {
    int pad0;
    unsigned int portEndpointId;
    int pad1[(0x8c - 8) / 4];
};

// keeps its own CNetLayer: C2065 'CNetLayer_data' : undeclared identifier
class CNetLayer {
public:
    int GetSessionEntryPort(unsigned int index);
private:
    CNetLayerData CNetLayer_data;
    int pad1[(0x43188 - 12) / 4];
    CNetLayerSessionListEntry* sessionEntries;
};

// FUNCTION: 0x00A33EE0
int CNetLayer::GetSessionEntryPort(unsigned int index)
{
    return CNetLayer_data.internal->GetEndpointPort(sessionEntries[index].portEndpointId);
}
