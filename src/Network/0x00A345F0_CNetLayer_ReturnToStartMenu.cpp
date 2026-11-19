class CClientExoApp {
public:
    void ReturnToStartMenu(int showCredits);
};

struct CNetLayerData {
    int pad0;
    CClientExoApp* owner;
};

// keeps its own CNetLayer: C2065 'CNetLayer_data' : undeclared identifier
class CNetLayer {
public:
    void ReturnToStartMenu(int value);
private:
    CNetLayerData CNetLayer_data;
    int pad1[(0x43220 - 8) / 4];
    int startMenuReturnArgument;
};

// FUNCTION: 0x00A345F0
void CNetLayer::ReturnToStartMenu(int value)
{
    startMenuReturnArgument = value;
    CNetLayer_data.owner->ReturnToStartMenu(0);
}
