class CNetLayerInternal {
public:
    void EndResolveHost();
};

class CNetLayer {
public:
    int EndResolveHost();
private:
    int pad0[2];
    CNetLayerInternal* internal;
    int pad1[0x431f4 / 4 - 3];
    int resolvingHost;
    int resolveFinished;
    int resolveResult;
    unsigned int resolveDeadlineTick;
};

// FUNCTION: 0x00A34430
int CNetLayer::EndResolveHost()
{
    internal->EndResolveHost();
    if (resolvingHost == 0)
        return 0;
    resolvingHost = 0;
    resolveFinished = 0;
    resolveResult = 0;
    resolveDeadlineTick = 0;
    return 1;
}
