// Candidate for 0x00A345E0 CNetLayer::GetUdpSocket. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

struct Stub
{
    int* GetDword_0x10();
};

// keeps its own CNetLayer: C2027 use of undefined type 'CNetLayerInternal'
class CNetLayer
{
public:
    int* GetUdpSocket();

private:
    char pad0[8];
    Stub* internal;
};

// FUNCTION: 0x00A345E0
int* CNetLayer::GetUdpSocket()
{
    return this->internal->GetDword_0x10();
}
