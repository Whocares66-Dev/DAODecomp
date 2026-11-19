// Candidate for 0x00A35640 CNetLayer::GetPlayerInfo. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

struct CNetLayerPlayerInfo {
    int pad[0x40];
};

class CNetLayer {
public:
    void* GetPlayerInfo(unsigned int index);
private:
    int pad0[0x2550 / 4];
    CNetLayerPlayerInfo players[4];
};

// FUNCTION: 0x00A35640
void* CNetLayer::GetPlayerInfo(unsigned int index)
{
    if (index <= 4)
        return this->players + index;
    return 0;
}
