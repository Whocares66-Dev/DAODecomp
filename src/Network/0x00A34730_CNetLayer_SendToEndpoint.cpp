class CNetLayerInternal {
public:
    int SendDatagram(int endpointId, void* data, unsigned int size, int kind, unsigned short port);
};

class CNetLayer {
public:
    int SendToEndpoint(int endpointId, void* data, unsigned int length, int kind, int port);
private:
    int pad0[2];
    CNetLayerInternal* internal;
};

// FUNCTION: 0x00A34730
int CNetLayer::SendToEndpoint(int endpointId, void* data, unsigned int length, int kind, int port)
{
    if (endpointId != -1)
        return internal->SendDatagram(endpointId, data, length, kind, (unsigned short)port);
    return 0;
}
