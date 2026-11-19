// Candidate for 0x00A338D0 CNetLayer::GetLocalAddressCount. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class CNetLayerInternal
{
public:
    int GetLocalAddressCount(int kind);  // 0x00A41080
};

class CNetLayerData
{
public:
    int unk0;
    int unk4;
    CNetLayerInternal* internal;
};

// keeps its own CNetLayer: C2065 'CNetLayer_data' : undeclared identifier
class CNetLayer
{
public:
    CNetLayerData CNetLayer_data;
    int GetLocalAddressCount(int kind);
};

// FUNCTION: 0x00A338D0
int CNetLayer::GetLocalAddressCount(int kind)
{
    return CNetLayer_data.internal->GetLocalAddressCount(kind);
}
