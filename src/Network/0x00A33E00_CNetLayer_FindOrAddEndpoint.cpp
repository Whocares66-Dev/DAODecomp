extern int DAT_00B58DF4;

class CNetLayerInternal {
public:
    int FindOrAddEndpoint(int kind, void* address, int unused, unsigned short port);
};

class CNetLayer {
public:
    int PurgeStaleEndpoints();
    int FindOrAddEndpoint(int kind, void* address, int flags, unsigned int port);
private:
    int pad0[2];
    CNetLayerInternal* internal;
};

// FUNCTION: 0x00A33E00
int CNetLayer::FindOrAddEndpoint(int kind, void* address, int flags, unsigned int port)
{
    int result = internal->FindOrAddEndpoint(kind, address, flags, port);
    if (result == DAT_00B58DF4) {
        PurgeStaleEndpoints();
        result = internal->FindOrAddEndpoint(kind, address, flags, port);
    }
    return result;
}
