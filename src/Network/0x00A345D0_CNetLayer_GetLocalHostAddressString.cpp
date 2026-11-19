// Candidate for 0x00A345D0 CNetLayer::GetLocalHostAddressString. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class CNetLayerInternal {
public:
    void* GetLocalHostAddressString();
};

class CNetLayer {
public:
    int pad0[2];
    CNetLayerInternal* internal;
    void* GetLocalHostAddressString();
};

// FUNCTION: 0x00A345D0
void* CNetLayer::GetLocalHostAddressString()
{
    return internal->GetLocalHostAddressString();
}
