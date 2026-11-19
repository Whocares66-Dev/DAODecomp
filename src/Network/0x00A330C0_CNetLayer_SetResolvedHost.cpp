class CNetLayerInternal {
public:
    void SetResolvedHost(void* hostent);
};

class CNetLayer {
public:
    void SetResolvedHost(void* hostent);
private:
    int pad0[2];
    CNetLayerInternal* internal;
};

// FUNCTION: 0x00A330C0
void CNetLayer::SetResolvedHost(void* hostent)
{
    internal->SetResolvedHost(hostent);
}
