// Candidate for 0x00A33ED0 CNetLayer::GetLocalPort. Check: python tools/daocheck.py <this file>

extern int DAT_00B58E00;

class CNetLayerInternal {
public:
    int GetBoundPort(int kind);
};

class CNetLayer {
public:
    int GetLocalPort();
private:
    int pad0[2];
    CNetLayerInternal* internal;
};

// FUNCTION: 0x00A33ED0
int CNetLayer::GetLocalPort()
{
    return internal->GetBoundPort(DAT_00B58E00);
}
