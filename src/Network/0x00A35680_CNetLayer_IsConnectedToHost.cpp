class CNetLayer {
public:
    int IsConnectedToHost();
private:
    int pad0[0x431b4 / 4];
    int hostConnected;
    int pad1[(0x43204 - 0x431b8) / 4];
    int hostWindowIndex;
};

// FUNCTION: 0x00A35680
int CNetLayer::IsConnectedToHost()
{
    if (hostWindowIndex != -1 && hostConnected != 0)
        return 1;
    return 0;
}
