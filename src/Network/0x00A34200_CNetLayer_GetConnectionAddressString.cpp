extern int g_emptyString;

class CNetLayerInternal {
public:
    void* GetEndpointAddressString(unsigned int endpointId);
};

struct CNetLayerWindow {
    int pad0[3];
    int state;
    int connectionId;
    int pad1[1];
    int endpointId;
    int pad2[(0x950 - 0x1c) / 4];
};

// keeps its own CNetLayer: DIFFERS 0x00a34200 CNetLayer::GetConnectionAddressString  (72 bytes)
class CNetLayer {
public:
    void* GetConnectionAddressString(int connectionId);
private:
    int pad0[2];
    CNetLayerInternal* internal;
    CNetLayerWindow windows[4];
};

// FUNCTION: 0x00A34200
void* CNetLayer::GetConnectionAddressString(int connectionId)
{
    unsigned int i = 0;
    while (windows[i].state != 1 || windows[i].connectionId != connectionId) {
        i++;
        if (i >= 4)
            return (void*)&g_emptyString;
    }
    return internal->GetEndpointAddressString(windows[i].endpointId);
}
