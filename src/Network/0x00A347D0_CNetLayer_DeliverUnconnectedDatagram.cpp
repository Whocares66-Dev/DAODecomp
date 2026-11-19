// Stand-in for the object at CNetLayer+4 (its thiscall target is folded to Stub::ReturnOne_16).
class CNetLayerInternal {
public:
    int ReturnOne_16(unsigned int endpointId, void* data, unsigned int size, int flag);
};

class CNetLayer {
public:
    int DeliverUnconnectedDatagram(unsigned int endpointId, void* data, unsigned int size);
private:
    int pad0;
    CNetLayerInternal* internal;
};

// FUNCTION: 0x00A347D0
int CNetLayer::DeliverUnconnectedDatagram(unsigned int endpointId, void* data, unsigned int size)
{
    return internal->ReturnOne_16(endpointId, data, size, 1);
}
