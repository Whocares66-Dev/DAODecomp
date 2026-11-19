class CNetLayerInternal {
public:
    int IsEndpointAddressLocal(unsigned int endpointId);
};

struct CNetLayerWindow {
    unsigned int endpointId;
    int pad[595];
};

class CNetLayer {
public:
    int IsHostAddressLocal();
private:
    int pad0[2];
    CNetLayerInternal* internal;
    int pad1[6];
    CNetLayerWindow windows[113];
    int pad2[1380];
    int hostWindowIndex;
};

// FUNCTION: 0x00A341E0
int CNetLayer::IsHostAddressLocal()
{
    unsigned int id = windows[hostWindowIndex].endpointId;
    return internal->IsEndpointAddressLocal(id);
}
